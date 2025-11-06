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

NS_LOG_COMPONENT_DEFINE("Lab2Part1");

static std::map<uint32_t, Ptr<OutputStreamWrapper>> g_cwndStream;

static void
CwndChangeCallback(Ptr<OutputStreamWrapper> stream, uint32_t oldCwnd, uint32_t newCwnd)
{
    *stream->GetStream() << Simulator::Now().GetSeconds() << " " << newCwnd << std::endl;
}

static void
SetupCwndTrace(uint32_t nodeId, uint32_t socketId, Ptr<OutputStreamWrapper> stream)
{
    Config::ConnectWithoutContext("/NodeList/" + std::to_string(nodeId) +
                                      "/$ns3::TcpL4Protocol/SocketList/" +
                                      std::to_string(socketId) + "/CongestionWindow",
                                  MakeBoundCallback(&CwndChangeCallback, stream));
}

int
main(int argc, char* argv[])
{
    std::string dataRate = "1Mbps";
    std::string delay = "20ms";
    std::string transport_prot = "TcpCubic";
    uint32_t nFlows = 1;
    double errorRate = 0.00001;
    double simulationTime = 20.0;
    double sourceStartTime = 1.0;
    double sinkStartTime = 0.0;

    CommandLine cmd(__FILE__);
    cmd.AddValue("dataRate", "DataRate do bottleneck", dataRate);
    cmd.AddValue("delay", "Bottleneck delay", delay);
    cmd.AddValue("errorRate", "Error rate de bits do Bottleneck", errorRate);
    cmd.AddValue("nFlows", "Número de fluxos TCP (max 20)", nFlows);
    cmd.AddValue("transport_prot",
                 "Protocolo de transporte - TcpCubic ou TcpNewReno",
                 transport_prot);
    cmd.Parse(argc, argv);

    if (nFlows > 20)
    {
        NS_LOG_WARN("nFlows nao pode ser maior que 20. Forcado pra 20.\n");
        std::cerr << "nFlows nao pode ser maior que 20. Forcado pra 20." << std::endl;
        nFlows = 20;
    }

    std::string tcpProtocolName = "ns3::" + transport_prot;
    TypeId tcpTid;

    NS_ABORT_MSG_UNLESS(TypeId::LookupByNameFailSafe(tcpProtocolName, &tcpTid),
                        "TypeId " << tcpProtocolName << " não encontrado");

    Config::SetDefault("ns3::TcpL4Protocol::SocketType", TypeIdValue(tcpTid));

    NS_LOG_INFO("Criando nós...");
    NodeContainer nodes;
    nodes.Create(4);
    NodeContainer n0n1 = NodeContainer(nodes.Get(0), nodes.Get(1));
    NodeContainer n1n2 = NodeContainer(nodes.Get(1), nodes.Get(2));
    NodeContainer n2n3 = NodeContainer(nodes.Get(2), nodes.Get(3));

    InternetStackHelper stack;
    stack.Install(nodes);

    PointToPointHelper p2pSourceLink;
    p2pSourceLink.SetDeviceAttribute("DataRate", StringValue("100Mbps"));
    p2pSourceLink.SetChannelAttribute("Delay", StringValue("0.01ms"));
    PointToPointHelper p2pBottleneckLink;
    p2pBottleneckLink.SetDeviceAttribute("DataRate", StringValue(dataRate));
    p2pBottleneckLink.SetChannelAttribute("Delay", StringValue(delay));
    PointToPointHelper p2pDestLink;
    p2pDestLink.SetDeviceAttribute("DataRate", StringValue("100Mbps"));
    p2pDestLink.SetChannelAttribute("Delay", StringValue("0.01ms"));

    Ptr<UniformRandomVariable> uv = CreateObject<UniformRandomVariable>();
    Ptr<RateErrorModel> em = CreateObject<RateErrorModel>();
    em->SetAttribute("ErrorRate", DoubleValue(errorRate));

    NetDeviceContainer bottleneckDevices = p2pBottleneckLink.Install(n1n2);
    bottleneckDevices.Get(1)->SetAttribute("ReceiveErrorModel", PointerValue(em));
    NetDeviceContainer sourceDevices = p2pSourceLink.Install(n0n1);
    NetDeviceContainer destDevices = p2pDestLink.Install(n2n3);

    Ipv4AddressHelper address;
    address.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer i0i1 = address.Assign(sourceDevices);
    address.SetBase("10.1.2.0", "255.255.255.0");
    Ipv4InterfaceContainer i1i2 = address.Assign(bottleneckDevices);
    address.SetBase("10.1.3.0", "255.255.255.0");
    Ipv4InterfaceContainer i2i3 = address.Assign(destDevices);

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();
    uint16_t sinkPortBase = 8080;

    ApplicationContainer sinkApps;
    ApplicationContainer sourceApps;

    AsciiTraceHelper ascii;
    for (uint32_t i = 0; i < nFlows; ++i)
    {
        uint16_t port = sinkPortBase + i;
        Address sinkAddress(InetSocketAddress(Ipv4Address::GetAny(), port));
        PacketSinkHelper packetSink("ns3::TcpSocketFactory", sinkAddress);
        ApplicationContainer sinkApp = packetSink.Install(nodes.Get(3));
        sinkApp.Start(Seconds(sinkStartTime));
        sinkApp.Stop(Seconds(simulationTime));
        sinkApps.Add(sinkApp);

        Address remoteAddress(InetSocketAddress(i2i3.GetAddress(1), port));
        BulkSendHelper bulkSend("ns3::TcpSocketFactory", remoteAddress);
        bulkSend.SetAttribute("MaxBytes", UintegerValue(0));
        ApplicationContainer sourceApp = bulkSend.Install(nodes.Get(0));
        sourceApp.Start(Seconds(sourceStartTime));
        sourceApp.Stop(Seconds(simulationTime));
        sourceApps.Add(sourceApp);

        std::string tracePrefix = "lab2-part1-" + transport_prot + "-flow" + std::to_string(i);
        g_cwndStream[i] = ascii.CreateFileStream(tracePrefix + ".cwnd");

        Simulator::Schedule(Seconds(sourceStartTime + 0.001),
                            &SetupCwndTrace,
                            nodes.Get(0)->GetId(),
                            i,
                            g_cwndStream[i]);
    }

    NS_LOG_INFO("Comecando a simulacao...");
    Simulator::Stop(Seconds(simulationTime));
    Simulator::Run();
    NS_LOG_INFO("simulacao concluida.");

    double activeTime = simulationTime - sourceStartTime;
    std::cout << "\n--- Resultados de Goodput (" << transport_prot << ", " << nFlows
              << " fluxos) ---" << std::endl;
    double aggregateGoodput = 0.0;
    for (uint32_t i = 0; i < nFlows; ++i)
    {
        Ptr<Application> app = sinkApps.Get(i);
        Ptr<PacketSink> sink = app->GetObject<PacketSink>();
        uint64_t totalBytes = sink->GetTotalRx();
        double goodput = (totalBytes * 8.0) / activeTime;
        aggregateGoodput += goodput;
        std::cout << "Fluxo " << i << " (Porta " << (sinkPortBase + i) << "): " << goodput << " bps"
                  << std::endl;
    }

    if (nFlows > 1)
    {
        std::cout << "Goodput acumulado: " << aggregateGoodput << " bps" << std::endl;
    }

    std::cout << "///////////////////////////////////////////" << std::endl;

    Simulator::Destroy();
    return 0;
}
