/*
 * SPDX-License-Identifier: GPL-2.0-only
 */

#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"

// Default Network Topology
//
//       10.1.1.0
// n0 -------------- n1
//    point-to-point
//

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("Lab1Part1");

int
main(int argc, char* argv[])
{
    uint32_t nClients = 1;
    uint32_t nPackets = 1;

    CommandLine cmd(__FILE__);
    cmd.AddValue("nClients", "O número de nós de clientes. Sendo o maximo 5", nClients);
    cmd.AddValue("nPackets",
                 "O número de pacotes enviados por cada cliente. Sendo o maximo 5",
                 nPackets);
    cmd.Parse(argc, argv);

    if (nClients > 5)
    {
        NS_LOG_WARN("O parametro 'nClients' nao deveria ser maior que 5. Ajustando-o para 5.\n");
        std::cerr << "O parametro 'nClients' nao deveria ser maior que 5. Ajustando-o para 5.\n";
        nClients = 5;
    }

    if (nPackets > 5)
    {
        NS_LOG_WARN("O parametro 'nPackets' nao deveria ser maior que 5. Ajustando-o para 5.\n");
        std::cerr << "O parametro 'nPackets' nao deveria ser maior que 5. Ajustando-o para 5.\n";
        nPackets = 5;
    }

    Time::SetResolution(Time::NS);
    LogComponentEnable("UdpEchoClientApplication", LOG_LEVEL_INFO);
    LogComponentEnable("UdpEchoServerApplication", LOG_LEVEL_INFO);

    NodeContainer server;
    server.Create(1);

    NodeContainer clients;
    clients.Create(nClients);

    PointToPointHelper pointToPoint;
    pointToPoint.SetDeviceAttribute("DataRate", StringValue("5Mbps"));
    pointToPoint.SetChannelAttribute("Delay", StringValue("2ms"));

    InternetStackHelper stack;
    stack.Install(server);
    stack.Install(clients);

    std::vector<NetDeviceContainer> clientDevicesVector(nClients);
    std::vector<Ipv4InterfaceContainer> clientInterfacesVector(nClients);

    Ipv4AddressHelper address;

    for (uint32_t i = 0; i < nClients; ++i)
    {
        NetDeviceContainer deviceContainer;
        if (i == 0)
        {
            deviceContainer = pointToPoint.Install(clients.Get(i), server.Get(0));
        }
        else
        {
            deviceContainer = pointToPoint.Install(server.Get(0), clients.Get(i));
        }
        clientDevicesVector[i] = deviceContainer;

        std::string ipBase = "10.1." + std::to_string(i + 1) + ".0";
        address.SetBase(Ipv4Address(ipBase.c_str()), "255.255.255.0");

        clientInterfacesVector[i] = address.Assign(clientDevicesVector[i]);
    }

    Ipv4Address ipServer = clientInterfacesVector[0].GetAddress(1);

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    UdpEchoServerHelper echoServer(15);
    ApplicationContainer serverApps = echoServer.Install(server.Get(0));
    serverApps.Start(Seconds(1.0));
    serverApps.Stop(Seconds(20.0));

    Ptr<UniformRandomVariable> startTime = CreateObject<UniformRandomVariable>();
    startTime->SetAttribute("Min", DoubleValue(2.0));
    startTime->SetAttribute("Max", DoubleValue(7.0));

    for (uint32_t i = 0; i < nClients; ++i)
    {
        UdpEchoClientHelper echoClient(ipServer, 15);
        echoClient.SetAttribute("MaxPackets", UintegerValue(nPackets));
        echoClient.SetAttribute("Interval", TimeValue(Seconds(1)));
        echoClient.SetAttribute("PacketSize", UintegerValue(1024));

        ApplicationContainer clientApps = echoClient.Install(clients.Get(i));
        clientApps.Start(Seconds(startTime->GetValue()));
        clientApps.Stop(Seconds(20.0));
    }

    Simulator::Stop(Seconds(20.0));
    Simulator::Run();
    Simulator::Destroy();
    return 0;
}
