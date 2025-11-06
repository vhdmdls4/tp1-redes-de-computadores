/*
 * Copyright (c) 2013 ResiliNets, ITTC, University of Kansas
 *
 * SPDX-License-Identifier: GPL-2.0-only
 *
 * Authors: Justin P. Rohrer, Truc Anh N. Nguyen <annguyen@ittc.ku.edu>, Siddharth Gangadhar
 * <siddharth@ittc.ku.edu>
 *
 * James P.G. Sterbenz <jpgs@ittc.ku.edu>, director
 * ResiliNets Research Group  https://resilinets.org/
 * Information and Telecommunication Technology Center (ITTC)
 * and Department of Electrical Engineering and Computer Science
 * The University of Kansas Lawrence, KS USA.
 *
 * Work supported in part by NSF FIND (Future Internet Design) Program
 * under grant CNS-0626918 (Postmodern Internet Architecture),
 * NSF grant CNS-1050226 (Multilayer Network Resilience Analysis and Experimentation on GENI),
 * US Department of Defense (DoD), and ITTC at The University of Kansas.
 *
 * "TCP Westwood(+) Protocol Implementation in ns-3"
 * Siddharth Gangadhar, Trúc Anh Ngọc Nguyễn , Greeshma Umapathi, and James P.G. Sterbenz,
 * ICST SIMUTools Workshop on ns-3 (WNS3), Cannes, France, March 2013
 */

#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/enum.h"
#include "ns3/error-model.h"
#include "ns3/event-id.h"
#include "ns3/flow-monitor-helper.h"
#include "ns3/internet-module.h"
#include "ns3/ipv4-global-routing-helper.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/tcp-header.h"
#include "ns3/traffic-control-module.h"
#include "ns3/udp-header.h"

#include <fstream>
#include <iostream>
#include <map>
#include <string>

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("Lab2Part2");

int
main(int argc, char* argv[])
{
    std::string dataRate = "1Mbps";
    std::string delay = "20ms";
    double errorRate = 0.00001;

    uint32_t nFlows = 2;
    std::string transport_prot = "TcpCubic";
    double simulationTime = 20.0;
    double sourceStartTime = 1.0;
    double sinkStartTime = 0.0;

    uint32_t run = 0;

    CommandLine cmd(__FILE__);
    cmd.AddValue("dataRate", "Taxa de dados do link de gargalo", dataRate);
    cmd.AddValue("delay", "Atraso do link de gargalo", delay);
    cmd.AddValue("errorRate", "Taxa de erro de bits do link de gargalo", errorRate);
    cmd.AddValue("nFlows", "Número de fluxos TCP (max 20, deve ser par)", nFlows);
    cmd.AddValue("transport_prot",
                 "Protocolo de transporte (TcpCubic ou TcpNewReno)",
                 transport_prot);
    cmd.AddValue("run", "Índice da execução (para SetRun)", run);
    cmd.Parse(argc, argv);

    if (nFlows > 20)
    {
        std::cerr << "nFlows nao pode ser maior que 20. Forcado pra 20." << std::endl;
        nFlows = 20;
    }
    if (nFlows % 2 != 0)
    {
        std::cerr << "nFlows deve ser par. Ajustando para p " << (nFlows + 1) << "." << std::endl;
        nFlows += 1;
    }

    SeedManager::SetSeed(123456789);
    SeedManager::SetRun(run);

    std::string tcpProtocolName = "ns3::" + transport_prot;
    TypeId tcpTid;
    NS_ABORT_MSG_UNLESS(TypeId::LookupByNameFailSafe(tcpProtocolName, &tcpTid),
                        "TypeId " << tcpProtocolName << " não encontrado");
    Config::SetDefault("ns3::TcpL4Protocol::SocketType", TypeIdValue(tcpTid));

    NS_LOG_INFO("Criando 5 nós...");
    NodeContainer nodes;
    nodes.Create(5);
    NodeContainer n0n1 = NodeContainer(nodes.Get(0), nodes.Get(1));
    NodeContainer n1n2 = NodeContainer(nodes.Get(1), nodes.Get(2));
    NodeContainer n2n3 = NodeContainer(nodes.Get(2), nodes.Get(3));
    NodeContainer n2n4 = NodeContainer(nodes.Get(2), nodes.Get(4));

    InternetStackHelper stack;
    stack.Install(nodes);

    PointToPointHelper p2pSourceLink;
    p2pSourceLink.SetDeviceAttribute("DataRate", StringValue("100Mbps"));
    p2pSourceLink.SetChannelAttribute("Delay", StringValue("0.01ms"));

    PointToPointHelper p2pBottleneckLink;
    p2pBottleneckLink.SetDeviceAttribute("DataRate", StringValue(dataRate));
    p2pBottleneckLink.SetChannelAttribute("Delay", StringValue(delay));

    PointToPointHelper p2pDest1Link;
    p2pDest1Link.SetDeviceAttribute("DataRate", StringValue("100Mbps"));
    p2pDest1Link.SetChannelAttribute("Delay", StringValue("0.01ms"));

    PointToPointHelper p2pDest2Link;
    p2pDest2Link.SetDeviceAttribute("DataRate", StringValue("100Mbps"));
    p2pDest2Link.SetChannelAttribute("Delay", StringValue("50ms"));

    Ptr<RateErrorModel> em = CreateObject<RateErrorModel>();
    em->SetAttribute("ErrorRate", DoubleValue(errorRate));

    NetDeviceContainer bottleneckDevices = p2pBottleneckLink.Install(n1n2);
    bottleneckDevices.Get(1)->SetAttribute("ReceiveErrorModel", PointerValue(em));

    NetDeviceContainer sourceDevices = p2pSourceLink.Install(n0n1);
    NetDeviceContainer dest1Devices = p2pDest1Link.Install(n2n3);
    NetDeviceContainer dest2Devices = p2pDest2Link.Install(n2n4);

    Ipv4AddressHelper address;
    address.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer i0i1 = address.Assign(sourceDevices);

    address.SetBase("10.1.2.0", "255.255.255.0");
    Ipv4InterfaceContainer i1i2 = address.Assign(bottleneckDevices);

    address.SetBase("10.1.3.0", "255.255.255.0");
    Ipv4InterfaceContainer i2i3 = address.Assign(dest1Devices);

    address.SetBase("10.1.4.0", "255.255.255.0");
    Ipv4InterfaceContainer i2i4 = address.Assign(dest2Devices);

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    uint16_t sinkPortBase = 8080;
    ApplicationContainer sinkAppsDest1;
    ApplicationContainer sinkAppsDest2;
    ApplicationContainer sourceApps;

    for (uint32_t i = 0; i < nFlows; ++i)
    {
        uint16_t port = sinkPortBase + i;
        Address remoteAddress;
        Ptr<Node> sinkNode;

        if (i % 2 == 0)
        {
            remoteAddress = InetSocketAddress(i2i3.GetAddress(1), port);
            sinkNode = nodes.Get(3);
        }
        else
        {
            remoteAddress = InetSocketAddress(i2i4.GetAddress(1), port);
            sinkNode = nodes.Get(4);
        }

        Address sinkAddress(InetSocketAddress(Ipv4Address::GetAny(), port));
        PacketSinkHelper packetSink("ns3::TcpSocketFactory", sinkAddress);
        ApplicationContainer sinkApp = packetSink.Install(sinkNode);
        sinkApp.Start(Seconds(sinkStartTime));
        sinkApp.Stop(Seconds(simulationTime));

        if (i % 2 == 0)
        {
            sinkAppsDest1.Add(sinkApp);
        }
        else
        {
            sinkAppsDest2.Add(sinkApp);
        }

        BulkSendHelper bulkSend("ns3::TcpSocketFactory", remoteAddress);
        bulkSend.SetAttribute("MaxBytes", UintegerValue(0));
        ApplicationContainer sourceApp = bulkSend.Install(nodes.Get(0));
        sourceApp.Start(Seconds(sourceStartTime));
        sourceApp.Stop(Seconds(simulationTime));
        sourceApps.Add(sourceApp);
    }

    NS_LOG_INFO("Iniciando Simulação (Parte 2)...");
    Simulator::Stop(Seconds(simulationTime));
    Simulator::Run();
    NS_LOG_INFO("Simulação Concluída.");

    double activeTime = simulationTime - sourceStartTime;
    std::cout << "\n--- Resultados de Goodput (" << transport_prot << ", " << nFlows
              << " fluxos, Run " << run << ") ---" << std::endl;

    uint32_t numFlowsDest1 = sinkAppsDest1.GetN();
    double totalGoodputDest1 = 0.0;
    for (uint32_t i = 0; i < numFlowsDest1; ++i)
    {
        Ptr<Application> app = sinkAppsDest1.Get(i);
        Ptr<PacketSink> sink = app->GetObject<PacketSink>();
        totalGoodputDest1 += (sink->GetTotalRx() * 8.0) / activeTime;
    }
    double avgGoodputDest1 = (numFlowsDest1 > 0) ? (totalGoodputDest1 / numFlowsDest1) : 0;

    uint32_t numFlowsDest2 = sinkAppsDest2.GetN();
    double totalGoodputDest2 = 0.0;
    for (uint32_t i = 0; i < numFlowsDest2; ++i)
    {
        Ptr<Application> app = sinkAppsDest2.Get(i);
        Ptr<PacketSink> sink = app->GetObject<PacketSink>();
        totalGoodputDest2 += (sink->GetTotalRx() * 8.0) / activeTime;
    }
    double avgGoodputDest2 = (numFlowsDest2 > 0) ? (totalGoodputDest2 / numFlowsDest2) : 0;

    std::cout << "Avg Goodput (dest1 - 0.01ms): " << avgGoodputDest1 << " bps" << std::endl;
    std::cout << "Avg Goodput (dest2 - 50ms): " << avgGoodputDest2 << " bps" << std::endl;
    std::cout << "------------------------------------------" << std::endl;

    Simulator::Destroy();
    return 0;
}
