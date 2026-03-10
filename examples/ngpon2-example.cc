/* -*-  Mode: C++; c-file-style: "gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2020 Yu Nakayama and Ryoma Yasunaga
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation;
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 * Author: Yu Nakayama <yu.nakayama@neko9.org>
 */

/**************************************************************
*
* This script will create user nodes and remote nodes to generate two-way traffic.
*
*                       P2P                                  P2P
*  Remote node 1 -----------------     ------------ ONU 1 ---------- User node 1
*       .                         \   /              .
*       .                          OLT               .
*       .               P2P       /   \              .       P2P
*  Remote node n -----------------     ------------ ONU n ---------- User node 2
*
**************************************************************/

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/ipv4.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
#include "ns3/object-factory.h"
#include "ns3/applications-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/config-store.h"
#include "ns3/tcp-header.h"
#include "ns3/udp-header.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/flow-monitor-helper.h"

#include "ns3/ngpon2-helper.h"
#include "ns3/ngpon2-config-db.h"
#include "ns3/ngpon2-channel.h"
#include "ns3/ngpon2-onu-net-device.h"
#include "ns3/ngpon2-olt-net-device.h"
#include "ns3/ngpon2-module.h"
#include "ns3/stats-module.h"
#include "ngpon2-example.h"

#include <iostream>
#include <iomanip>
#include <unistd.h>
#include <fstream>
#include <string>
#include <sstream>
#include <math.h>

NS_LOG_COMPONENT_DEFINE ("ngpon2-example");

NetSim::NetSim()
{
  ranSeed = getpid();
  flowId = 1;
  queueId = 1;
  numberOfOnus = 16;
  simTime = 2.0;
  bufferTime = 10.1;
  distance = 50;
  flowRate = "1000Mbps";
  flowType = "Constant";
  thLogType = "true";
  cwLogType = "false";
  ngpon2LogType = "false";
  confirmRoute = "false";
}

NetSim::~NetSim()
{
  
}

void // print elapsed time in simulation
NetSim::PrintRunning()
{
  std::cout << Simulator::Now ().GetSeconds () << " seconds" << std::endl;
  Simulator::Schedule (Seconds (0.1), &NetSim::PrintRunning, this);
}

void // print routing table for node
NetSim::PrintRoutingTable (Ptr<Node> n)
{
  Ptr<Ipv4StaticRouting> routing = 0;
  Ipv4StaticRoutingHelper routingHelper;
  Ptr<Ipv4> ipv4 = n->GetObject<Ipv4> ();
  uint32_t nbRoutes = 0;
  Ipv4RoutingTableEntry route;
  
  routing = routingHelper.GetStaticRouting (ipv4);
  nbRoutes = routing->GetNRoutes ();
  
  std::cout << "----------------------------" << std::endl;
  std::cout << "Destination\t" << "Network mask\t" << "Gateway\t" << "I/F" << std::endl;
  for (uint32_t i = 0; i < nbRoutes; i++) {
    route = routing->GetRoute (i);
    std::cout << route.GetDestNetwork () << "\t" << route.GetDestNetworkMask () << "\t" << route.GetGateway () << "\t" << route.GetInterface () << std::endl;
  }
  std::cout << "----------------------------" << std::endl;
}

void // monitor flow with FlowMonitor
NetSim::MonitorFlow(Ptr<FlowMonitor> monitor, Ptr<Ipv4FlowClassifier> classifier)
{
  AsciiTraceHelper ascii;
  monitor->CheckForLostPackets ();
  std::map<FlowId, FlowMonitor::FlowStats> stats = monitor->GetFlowStats ();
  std::string fnameFmon = std::string(STATSFILE) + "stats-flowmon.txt";
  Ptr<OutputStreamWrapper> streamFmon = ascii.CreateFileStream(fnameFmon);
  *streamFmon->GetStream() << "--------------------------------------" << std::endl;
  for(std::map<FlowId,FlowMonitor::FlowStats>::const_iterator i=stats.begin(); i!=stats.end(); ++i) {
    Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow (i->first);
    *streamFmon->GetStream() << "Flow " << i->first  << " (" << t.sourceAddress << " -> " << t.destinationAddress << ")\n";
    *streamFmon->GetStream() << "      Delay sum:   " << i->second.delaySum << "\n"; // Contains the sum of all end-to-end delays for all received packets of the flow.
    *streamFmon->GetStream() << "     Jitter sum:   " << i->second.jitterSum << "\n"; // Contains the sum of all end-to-end delay jitter (delay variation) values for all received packets of the flow. 
    *streamFmon->GetStream() << "       Tx Bytes:   " << i->second.txBytes << "\n"; // Total number of transmitted bytes for the flow.
    *streamFmon->GetStream() << "       Rx Bytes:   " << i->second.rxBytes << "\n"; // Total number of received bytes for the flow.
    *streamFmon->GetStream() << "     Tx Packets:   " << i->second.txPackets << "\n"; // Total number of transmitted packets for the flow.
    *streamFmon->GetStream() << "     Rx Packets:   " << i->second.rxPackets << "\n"; // Total number of received packets for the flow.
    *streamFmon->GetStream() << "   lost Packets:   " << i->second.lostPackets << "\n"; // Total number of packets that are assumed to be lost, i.e. those that were transmitted but have not been reportedly received or forwarded for a long time. 
    *streamFmon->GetStream() << "Times Forwarded:   " << i->second.timesForwarded << "\n\n"; // Contains the number of times a packet has been reportedly forwarded, summed for all received packets in the flow
    *streamFmon->GetStream() << "  Throughput: " << i->second.rxBytes * 8.0 / (i->second.timeLastRxPacket.GetSeconds() - i->second.timeFirstTxPacket.GetSeconds())/1000/1000  << " Mbps\n";
    *streamFmon->GetStream() << "--------------------------------------" << std::endl;
  }
  
  std::string fnameSum = std::string(STATSFILE) + "stats-summary.txt";
  Ptr<OutputStreamWrapper> streamSum = ascii.CreateFileStream(fnameSum);
  *streamSum->GetStream() << "SrcIP\t" << "DstIP\t" << "Packets\t"  << "Lost\t"<< "Throughput[Mbps]\t" << "Avg Delay[ms]\n"; // "Flow\t" << 
  for(std::map<FlowId,FlowMonitor::FlowStats>::const_iterator i=stats.begin(); i!=stats.end(); ++i) {
    Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow (i->first);
    //*streamSum->GetStream() << i->first << "\t";
    *streamSum->GetStream() << t.sourceAddress << "\t";
    *streamSum->GetStream() << t.destinationAddress << "\t";
    *streamSum->GetStream() << i->second.txPackets << "\t";
    *streamSum->GetStream() << i->second.lostPackets << "\t";
    *streamSum->GetStream() << i->second.rxBytes * 8.0 / (i->second.timeLastRxPacket.GetSeconds() - i->second.timeFirstTxPacket.GetSeconds())/1000/1000 << "\t";
    if(i->second.rxPackets > 0) {
      *streamSum->GetStream() << i->second.delaySum.GetMilliSeconds() / i->second.rxPackets << "\n";
    } else {
      *streamSum->GetStream() << "0" << "\n";
    }
  }
  
  std::string fnameFmonX = std::string(STATSFILE) + "stats-flowmon.xml";
  Ptr<OutputStreamWrapper> streamFmonX = ascii.CreateFileStream(fnameFmonX);
  monitor->SerializeToXmlFile(fnameFmonX, true, true);
}

void // set Bulk TCP flow from src to dst
NetSim::SetTcpBulkApp(Ptr <Node> src, Ptr <Node> dst, double start, double end, uint32_t maxbytes)
{
  Ptr<UniformRandomVariable> startTimeSeconds = CreateObject<UniformRandomVariable> ();
  startTimeSeconds->SetAttribute ("Min", DoubleValue (RAN_START_MIN));
  startTimeSeconds->SetAttribute ("Max", DoubleValue (RAN_START_MAX));
  Time startTime = Seconds (startTimeSeconds->GetValue () + start);
  Time endTime = Seconds (end);
  
  Ipv4InterfaceAddress dstadr = dst->GetObject <Ipv4> ()->GetAddress(1, 0);
  Address remoteAddr (InetSocketAddress (dstadr.GetLocal(), PORT + flowId));
  
  BulkSendHelper ftp  ("ns3::TcpSocketFactory", Address());
  ftp.SetAttribute ("Remote", AddressValue(remoteAddr));
  ftp.SetAttribute ("MaxBytes", UintegerValue (maxbytes)); // Amount of data to send in bytes (0 = unlimited)
  ApplicationContainer srcapp = ftp.Install (src);
  srcapp.Start (startTime);
  srcapp.Stop  (endTime);
  
  PacketSinkHelper sinkHelper ("ns3::TcpSocketFactory", Address (InetSocketAddress (Ipv4Address::GetAny (), PORT + flowId)));
  ApplicationContainer sinkapp = sinkHelper.Install (dst);
  sinkapp.Start (startTime);
  sinkapp.Stop  (endTime);
  
  if(thLogType.compare("true") == 0) {
    StartAppTrace(srcapp, sinkapp, "tcp", "bulk", start);
  }
  flowId += 1;
}

void // set OnOff TCP/UDP flow from src to dst
NetSim::SetOnOffApp(Ptr <Node> src, Ptr <Node> dst, double start, double end, std::string prt, std::string rate, uint32_t psize, std::string type, double p1, double p2, double p3, double p4, double p5, double p6)
{
  Ptr<UniformRandomVariable> startTimeSeconds = CreateObject<UniformRandomVariable> ();
  startTimeSeconds->SetAttribute ("Min", DoubleValue (RAN_START_MIN));
  startTimeSeconds->SetAttribute ("Max", DoubleValue (RAN_START_MAX));
  Time startTime = Seconds (startTimeSeconds->GetValue () + start);
  Time endTime = Seconds (end);
  
  ApplicationContainer srcapp;
  Ipv4InterfaceAddress dstadr = dst->GetObject <Ipv4> ()->GetAddress(1, 0);
  Address remoteAddr (InetSocketAddress (dstadr.GetLocal(), PORT + flowId));
  if(prt.compare("tcp") == 0) {
    OnOffHelper onoff ("ns3::TcpSocketFactory", Address());
    onoff = SetOnOffAttribute(onoff, remoteAddr, rate, psize, type, p1, p2, p3, p4, p5, p6);
    srcapp = onoff.Install (src);
  } else {
    OnOffHelper onoff ("ns3::UdpSocketFactory", Address());
    onoff = SetOnOffAttribute(onoff, remoteAddr, rate, psize, type, p1, p2, p3, p4, p5, p6);
    srcapp = onoff.Install (src);
  }
  srcapp.Start (startTime);
  srcapp.Stop  (endTime);
  
  ApplicationContainer sinkapp;
  if(prt.compare("tcp") == 0) {
    PacketSinkHelper sinkHelper ("ns3::TcpSocketFactory", Address (InetSocketAddress (Ipv4Address::GetAny (), PORT + flowId)));
    sinkapp = sinkHelper.Install (dst);
  } else {
    PacketSinkHelper sinkHelper ("ns3::UdpSocketFactory", Address (InetSocketAddress (Ipv4Address::GetAny (), PORT + flowId)));
    sinkapp = sinkHelper.Install (dst);
  }
  sinkapp.Start (startTime);
  sinkapp.Stop  (endTime);
  
  if(thLogType.compare("true") == 0) {
    StartAppTrace(srcapp, sinkapp, prt, "onoff", start);
  }
  flowId += 1;
}

void // set UDP Echo flow from src to dst
NetSim::SetUdpEchoApp(Ptr <Node> src, Ptr <Node> dst, double start, double end, uint32_t maxpackets, double interval, uint32_t psize)
{
  Ptr<UniformRandomVariable> startTimeSeconds = CreateObject<UniformRandomVariable> ();
  startTimeSeconds->SetAttribute ("Min", DoubleValue (RAN_START_MIN));
  startTimeSeconds->SetAttribute ("Max", DoubleValue (RAN_START_MAX));
  Time startTime = Seconds (startTimeSeconds->GetValue () + start);
  Time endTime = Seconds (end);
  
  UdpEchoServerHelper echoServer (PORT + flowId);
  ApplicationContainer srcapp = echoServer.Install (dst);
  srcapp.Start (startTime);
  srcapp.Stop  (endTime);
  
  Ipv4InterfaceAddress dstadr = dst->GetObject <Ipv4> ()->GetAddress(1, 0);
  UdpEchoClientHelper echoClient (dstadr.GetLocal(), PORT + flowId);
  echoClient.SetAttribute ("MaxPackets", UintegerValue (maxpackets));
  echoClient.SetAttribute ("Interval", TimeValue (Seconds (interval)));
  echoClient.SetAttribute ("PacketSize", UintegerValue (psize));
  ApplicationContainer sinkapp = echoClient.Install (src);
  sinkapp.Start (startTime);
  sinkapp.Stop  (endTime);
  
  if(thLogType.compare("true") == 0) {
    StartAppTrace(srcapp, sinkapp, "udp", "echo", start);
  }
  flowId += 1;
}

OnOffHelper // set attribute for OnOffHelper
NetSim::SetOnOffAttribute(OnOffHelper onoff, Address remoteAddr, std::string rate, uint32_t psize, std::string type, double p1, double p2, double p3, double p4, double p5, double p6)
{
  onoff.SetAttribute ("Remote", AddressValue(remoteAddr));
  onoff.SetAttribute ("DataRate", StringValue (rate));
  onoff.SetAttribute ("PacketSize", UintegerValue (psize));
  
  std::stringstream ss1, ss2, ss3, ss4, ss5, ss6;
  ss1 << p1;
  ss2 << p2;
  ss3 << p3;
  ss4 << p4;
  ss5 << p5;
  ss6 << p6;
  if(type.compare("Exponential") == 0) { // set on/off time randomly with exponential random distribution
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::ExponentialRandomVariable[Mean=" + ss1.str() + "]"));
    onoff.SetAttribute ("OffTime", StringValue ("ns3::ExponentialRandomVariable[Mean=" + ss2.str() + "]"));
  } else if(type.compare("Uniform") == 0) { // set on/off time randomly with uniform random distribution(on/off in seconds)
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::UniformRandomVariable[Min=" + ss1.str() + ",max=" + ss2.str() + "]"));
    onoff.SetAttribute ("OffTime", StringValue ("ns3::UniformRandomVariable[Min=" + ss3.str() + ",max=" + ss4.str() + "]"));
  } else if(type.compare("Pareto") == 0) {
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::ParetoRandomVariable[Bound=" + ss1.str() + ",Mean=" + ss2.str() + ",Shape=" + ss3.str() + "]"));
    onoff.SetAttribute ("OffTime" , StringValue ("ns3::ParetoRandomVariable[Bound=" + ss4.str() + ",Mean=" + ss5.str() + ",Shape=" + ss6.str() + "]"));
  } else if(type.compare("Normal") == 0) {
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::NormalRandomVariable[Mean=" + ss1.str() + ",Variance=" + ss2.str() + ",Bound=" + ss3.str() + "]"));
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::NormalRandomVariable[Mean=" + ss4.str() + ",Variance=" + ss5.str() + ",Bound=" + ss6.str() + "]"));
  } else if(type.compare("LogNormal") == 0) {
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::LogNormalRandomVariable[Mu=" + ss1.str() + ",Sigma=" + ss2.str() + "]"));
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::LogNormalRandomVariable[Mu=" + ss3.str() + ",Sigma=" + ss4.str() + "]"));
  } else if(type.compare("Gamma") == 0) {
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::GammaRandomVariable[Alpha=" + ss1.str() + ",Beta=" + ss2.str() + "]"));
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::GammaRandomVariable[Alpha=" + ss3.str() + ",Beta=" + ss4.str() + "]"));
  } else { // Constant
    onoff.SetAttribute ("OnTime" , StringValue ("ns3::ConstantRandomVariable[Constant=1]"));
    onoff.SetAttribute ("OffTime", StringValue ("ns3::ConstantRandomVariable[Constant=0]"));
  }
  return onoff;
}

void // start trace for application
NetSim::StartAppTrace(ApplicationContainer srcapp, ApplicationContainer sinkapp, std::string prt, std::string apptype, double start)
{
  AsciiTraceHelper ascii;
  std::stringstream ss;
  ss << flowId;
  
  std::string tf = std::string(STATSFILE) + "flowTH_" + ss.str() + ".txt";
  Ptr<OutputStreamWrapper> st1 = ascii.CreateFileStream(tf);
  *st1->GetStream() << "Time\t" << flowId << "\n";
  Simulator::Schedule (Seconds (TH_INTERVAL), &NetSim::TraceThroughput, this, sinkapp.Get(0), st1, flowId, 0);
  
  if(prt.compare("tcp") == 0 && cwLogType.compare("true") == 0) {
    std::string cf = std::string(STATSFILE) + "flowCW_" + ss.str() + ".txt";
    Ptr<OutputStreamWrapper> st2 = ascii.CreateFileStream(cf);
    *st2->GetStream() << "Time\t" << flowId << "\n";
    if(apptype.compare("bulk") == 0) {
      Simulator::Schedule (Seconds (start + CW_INTERVAL), &BulkEventWrapper, srcapp.Get(0), st2);
    } else if(apptype.compare("onoff") == 0) {
      Simulator::Schedule (Seconds (start + CW_INTERVAL), &OnOffEventWrapper, srcapp.Get(0), st2);
    }
  }
}

void // trace throughput in Mbps
NetSim::TraceThroughput (Ptr<Application> app, Ptr<OutputStreamWrapper> stream, uint32_t fid, uint32_t oldTotalBytes)
{
  //NS_LOG_FUNCTION(this);
  Ptr <PacketSink> pktSink = DynamicCast <PacketSink> (app);
  uint32_t newTotalBytes = pktSink->GetTotalRx ();
  *stream->GetStream() << Simulator::Now ().GetSeconds () << "\t" << (newTotalBytes - oldTotalBytes)*8.0/TH_INTERVAL/1000/1000 << std::endl;
  Simulator::Schedule (Seconds (TH_INTERVAL), &NetSim::TraceThroughput, this, app, stream, fid, newTotalBytes);
}

void 
NetSim::CwndTracer (Ptr<OutputStreamWrapper>stream, uint32_t oldcwnd, uint32_t newcwnd)
{
  *stream->GetStream() << Simulator::Now ().GetSeconds () << "\t" << newcwnd << std::endl;
}

void 
NetSim::BulkCwndTraceHandler (Ptr<Application> app, Ptr<OutputStreamWrapper> stream)
{
  Ptr<Socket> src_socket  = app->GetObject<BulkSendApplication>()->GetSocket();
  src_socket->TraceConnectWithoutContext("CongestionWindow", MakeBoundCallback(&CwndTracer, stream));
}

void 
NetSim::OnOffCwndTraceHandler (Ptr<Application> app, Ptr<OutputStreamWrapper> stream)
{
  Ptr<Socket> src_socket  = app->GetObject<OnOffApplication>()->GetSocket();
  src_socket->TraceConnectWithoutContext("CongestionWindow", MakeBoundCallback(&CwndTracer, stream));
}

void 
NetSim::BulkEventWrapper (Ptr<Application> app, Ptr<OutputStreamWrapper> st)
{
  Simulator::Schedule (Seconds (CW_INTERVAL), &BulkCwndTraceHandler, app, st);
}

void 
NetSim::OnOffEventWrapper (Ptr<Application> app, Ptr<OutputStreamWrapper> st)
{
  Simulator::Schedule (Seconds (CW_INTERVAL), &OnOffCwndTraceHandler, app, st);
}

void // start trace for queue
NetSim::StartQueueTrace (Ptr<NetDevice> dev, std::string type)
{
  Ptr<PointToPointNetDevice> nd = StaticCast<PointToPointNetDevice> (dev);
  Ptr<Queue> queue = nd->GetQueue ();
  
  AsciiTraceHelper ascii;
  std::stringstream ss;
  ss << queueId;
  
  std::string tf = std::string(STATSFILE) + "queue_" + ss.str() + ".txt";
  Ptr<OutputStreamWrapper> st1 = ascii.CreateFileStream(tf);
  *st1->GetStream() << "Time\t" << "size\t" << "received\t" << "dropped" << "\n";
  Simulator::Schedule (Seconds (TH_INTERVAL), &NetSim::TraceQueue, this, queueId, queue, st1, type);
  
  queueId += 1;
}

void // trace queue size/receive/drop in bytes/packets
NetSim::TraceQueue (int qid, Ptr<Queue> queue, Ptr<OutputStreamWrapper> stream, std::string type)
{
  uint32_t sizeB = queue->GetNBytes ();
  uint32_t sizeP = queue->GetNPackets ();
  uint32_t  recB = queue->GetTotalReceivedBytes ();
  uint32_t  recP = queue->GetTotalReceivedPackets ();
  uint32_t dropB = queue->GetTotalDroppedBytes ();
  uint32_t dropP = queue->GetTotalDroppedPackets ();
  
  if(type.compare("bytes") == 0) {
    *stream->GetStream() << Simulator::Now ().GetSeconds () << "\t" << sizeB << "\t" << recB << "\t" << dropB << std::endl;
  } else {
    *stream->GetStream() << Simulator::Now ().GetSeconds () << "\t" << sizeP << "\t" << recP << "\t" << dropP << std::endl;
  }
  Simulator::Schedule (Seconds (TH_INTERVAL), &NetSim::TraceQueue, this, qid, queue, stream, type);
}

void
NetSim::Configure()
{
  NS_LOG_FUNCTION(this);
  RngSeedManager::SetSeed (ranSeed);
  
  Config::SetDefault ("ns3::Ngpon2OltDbaMonitor::OutputFilename", StringValue (std::string("log/")));
  Config::SetDefault ("ns3::Ngpon2OltDwaMonitor::OutputFilename", StringValue (std::string("log/")));
  Config::SetDefault ("ns3::Ngpon2OltTrafficMonitor::OutputFilename", StringValue (std::string("log/")));
  Config::SetDefault ("ns3::Ngpon2OltTrafficMonitor::MonitorInterval", UintegerValue (1000000)); // nanosecond
  Config::SetDefault ("ns3::Ngpon2OnuDbaMonitor::OutputFilename", StringValue (std::string("log/")));
  Config::SetDefault ("ns3::Ngpon2OnuDwaMonitor::OutputFilename", StringValue (std::string("log/")));
  Config::SetDefault ("ns3::Ngpon2OnuTrafficMonitor::OutputFilename", StringValue (std::string("log/")));
  Config::SetDefault ("ns3::Ngpon2OnuTrafficMonitor::MonitorInterval", UintegerValue (1000000)); // nanosecond

  // XG-PON log
  //LogComponentEnable ("UdpEchoClientApplication", LOG_LEVEL_INFO);
  //LogComponentEnable ("UdpEchoServerApplication", LOG_LEVEL_INFO);
  //LogComponentEnable ("Ngpon2Channel", LOG_LEVEL_FUNCTION);
  //LogComponentEnable ("Ngpon2OltNetDevice", LOG_LEVEL_FUNCTION);
  //LogComponentEnable ("Ngpon2OnuNetDevice", LOG_LEVEL_FUNCTION);
  
  //LogComponentEnable ("Ngpon2XgemEngine", LOG_LEVEL_FUNCTION);
  //LogComponentEnable ("Ngpon2OltXgemEngine", LOG_LEVEL_FUNCTION);
  //LogComponentEnable ("Ngpon2OltFramingEngine", LOG_LEVEL_FUNCTION);
  //LogComponentEnable ("Ngpon2Phy", LOG_LEVEL_FUNCTION);
  //LogComponentEnable ("Ngpon2OnuXgemEngine", LOG_LEVEL_LOGIC);
  //LogComponentEnable ("Ngpon2OnuDbaEngine", LOG_LEVEL_LOGIC);
  //LogComponentEnable ("Ngpon2OnuFramingEngine", LOG_LEVEL_LOGIC);
  //LogComponentEnable ("Ngpon2OnuPhy", LOG_LEVEL_LOGIC);
  //LogComponentEnable ("Ngpon2OltSimpleDsScheduler", LOG_LEVEL_LOGIC);
  //LogComponentEnable ("Ngpon2OltDbaEngineRoundRobin", LOG_LEVEL_LOGIC);
  //LogComponentEnable ("Ngpon2OltDsSchedulerRoundRobin", LOG_LEVEL_LOGIC);
}

void
NetSim::CreateNetworkTopology()
{
  NS_LOG_FUNCTION(this);
  numberOfRemotes = numberOfOnus;
  remoteNodes.Create (numberOfRemotes);
  oltNodes.Create (1);
  onuNodes.Create (numberOfOnus);
  ngpon2Nodes.Add(oltNodes.Get(0));
  for(int i = 0; i < numberOfOnus; i++) {
    ngpon2Nodes.Add (onuNodes.Get(i));
  };
  userNodes.Create (numberOfOnus);
}

void
NetSim::ConfigureMobility()
{
  NS_LOG_FUNCTION(this);
  // ng-pon2
  MobilityHelper ngpon2Mobility;
  ngpon2Mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
  Ptr<ListPositionAllocator> ngpon2PositionAlloc = CreateObject <ListPositionAllocator>();
  ngpon2PositionAlloc->Add(Vector(distance, distance, 0));
  for(int i = 0; i < numberOfOnus; i++) {
    ngpon2PositionAlloc->Add(Vector(distance * 2, distance * i, 0));
  }
  ngpon2Mobility.SetPositionAllocator (ngpon2PositionAlloc);
  ngpon2Mobility.Install (ngpon2Nodes);
  // remote
  MobilityHelper remoteMobility;
  remoteMobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
  Ptr<ListPositionAllocator> remotePositionAlloc = CreateObject <ListPositionAllocator>();
  for(int i = 0; i < numberOfRemotes; i++) {
    remotePositionAlloc->Add(Vector(0, distance * i, 0));
  }
  remoteMobility.SetPositionAllocator (remotePositionAlloc);
  remoteMobility.Install (remoteNodes);
  // user
  MobilityHelper userMobility;
  userMobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
  Ptr<ListPositionAllocator> userPositionAlloc = CreateObject <ListPositionAllocator>();
  for(int i = 0; i < numberOfOnus; i++) {
    userPositionAlloc->Add(Vector(distance * 2 + 5, distance * i, 0));
  }
  userMobility.SetPositionAllocator (userPositionAlloc);
  userMobility.Install (userNodes);
}

void
NetSim::ConfigureDataLinkLayer()
{
  NS_LOG_FUNCTION(this);
  // NG-PON2
  Ngpon2ConfigDb& ngpon2ConfigDb = ngpon2Helper.GetConfigDb ( );
  // DBA
  ngpon2ConfigDb.SetOltDbaEngineTypeIdStr (0, "ns3::Ngpon2OltDbaEngineRoundRobin");
  ngpon2ConfigDb.SetOltDbaEngineTypeIdStr (1, "ns3::Ngpon2OltDbaEngineRoundRobin");
  ngpon2ConfigDb.SetOltDbaEngineTypeIdStr (2, "ns3::Ngpon2OltDbaEngineRoundRobin");
  ngpon2ConfigDb.SetOltDbaEngineTypeIdStr (3, "ns3::Ngpon2OltDbaEngineRoundRobin");
  // DWA
  ngpon2ConfigDb.SetOltDwaEngineTypeIdStr ("ns3::Ngpon2OltDwaEngineFixedRoundRobin");
  // Address
  ngpon2ConfigDb.SetOltNetmaskLen (16);
  ngpon2ConfigDb.SetOnuNetmaskLen (24);
  ngpon2ConfigDb.SetIpAddressFirstByteForNgpon2 (100);
  ngpon2ConfigDb.SetIpAddressFirstByteForOnus (70);
  ngpon2Helper.InitializeObjectFactories ( ); // Set TypeId String and other configuration related information through Ngpon2ConfigDb before this.
  // Queue
  //ngpon2Helper.SetQueueAttribute ("Mode", EnumValue (Ngpon2Queue::NGPON2_QUEUE_MODE_BYTES));
  //ngpon2Helper.SetQueueAttribute ("MaxBytes", UintegerValue(4294967295));
  ngpon2Helper.SetQueueAttribute ("Mode", EnumValue (Ngpon2Queue::NGPON2_QUEUE_MODE_PACKETS));
  ngpon2Helper.SetQueueAttribute ("MaxPackets", UintegerValue(10000000));
  
  ngpon2Devs = ngpon2Helper.Install (ngpon2Nodes); //0: olt; i (>0): onu
  
  // remote - OLT
  for(int i = 0; i < numberOfRemotes; i++) {
    PointToPointHelper p2ph_sni;
    p2ph_sni.SetDeviceAttribute ("DataRate", DataRateValue (DataRate ("10Gbps")));
    p2ph_sni.SetDeviceAttribute ("Mtu", UintegerValue (1500));
    p2ph_sni.SetChannelAttribute ("Delay", TimeValue (Seconds (0.010)));
    p2ph_sni.SetQueue("ns3::DropTailQueue", "MaxPackets", UintegerValue(1000000));
    sniDevs[i] = p2ph_sni.Install (remoteNodes.Get (i), oltNodes.Get(0));
  }
  
  // ONU - user
  for(int i = 0; i < numberOfOnus; i++) {
    PointToPointHelper p2ph_uni;
    p2ph_uni.SetDeviceAttribute ("DataRate", DataRateValue (DataRate ("10Gbps")));
    p2ph_uni.SetDeviceAttribute ("Mtu", UintegerValue (1500));
    p2ph_uni.SetChannelAttribute ("Delay", TimeValue (Seconds (0.001)));
    p2ph_uni.SetQueue("ns3::DropTailQueue", "MaxPackets", UintegerValue(1000000));
    uniDevs[i] = p2ph_uni.Install (onuNodes.Get(i), userNodes.Get(i));
  }
  
  // Queue trace
  for(int i = 0; i < numberOfOnus; i++) {
    //StartQueueTrace (ngpon2Devs.Get (i + 1), "packets"); // ONU up
  }
}

void 
NetSim::ConfigureNetworkLayer ()
{
  NS_LOG_FUNCTION(this);
  internet.Install (remoteNodes);
  internet.Install (ngpon2Nodes);
  internet.Install (userNodes);
  
  // PON (OLT - ONU)
  Ptr<Ngpon2OltNetDevice> tmpOltDevice = DynamicCast<Ngpon2OltNetDevice, NetDevice> (ngpon2Devs.Get(0));
  std::string ngpon2Ipbase = ngpon2Helper.GetNgpon2IpAddressBase ( );
  std::string ngpon2Netmask = ngpon2Helper.GetOltAddressNetmask();
  addressHelper.SetBase (ngpon2Ipbase.c_str(), ngpon2Netmask.c_str());
  ngpon2Interfaces = addressHelper.Assign (ngpon2Devs);
  for(int i = 0; i < (numberOfOnus + 1); i++) {
    addr = ngpon2Interfaces.GetAddress(i);
    Ptr<Ngpon2NetDevice> tmpOltDevice = DynamicCast<Ngpon2NetDevice, NetDevice> (ngpon2Devs.Get(i));
    tmpOltDevice->SetAddress (addr);
    
    if(i == 0) {
      NS_LOG_INFO("OLT-PON    IP Address: " << addr);
    } else {
      NS_LOG_INFO("ONU " << (i-1) << "-PON  IP Address: " << addr);
    }
  }
  
  // SNI (remote - OLT)
  for(uint32_t i = 0; i < numberOfRemotes; i++) {
    addressHelper.SetBase (Ipv4Address (20*256*256*256+i*256), "255.255.255.0");
    sniInterfaces[i] = addressHelper.Assign (sniDevs[i]);
    NS_LOG_INFO("remote  " << i << "  IP Address: " << sniInterfaces[i].GetAddress(0));
    NS_LOG_INFO("OLT-SNI " << i << "  IP Address: " << sniInterfaces[i].GetAddress(1));
  }
  
  // UNI (ONU - user)
  for(uint32_t i = 0; i < numberOfOnus; i++) {
    Ptr<Ngpon2OnuNetDevice> tmpOnuDevice = DynamicCast<Ngpon2OnuNetDevice, NetDevice> (ngpon2Devs.Get(i + 1));
    std::string onuIpbase = ngpon2Helper.GetOnuIpAddressBase (tmpOnuDevice);
    std::string onuNetmask = ngpon2Helper.GetOnuAddressNetmask();
    addressHelper.SetBase (onuIpbase.c_str(), onuNetmask.c_str());
    uniInterfaces[i] = addressHelper.Assign (uniDevs[i]);
    NS_LOG_INFO("ONU-UNI " << i << "  IP Address: " << uniInterfaces[i].GetAddress(0));
    NS_LOG_INFO("user    " << i << "  IP Address: " << uniInterfaces[i].GetAddress(1));
  }
  
  //set attributes for connections to be added as OMCI channel
  for(int i = 0; i < numberOfOnus; i++) { 
    Ptr<Ngpon2OltNetDevice> oltDevice = DynamicCast<Ngpon2OltNetDevice, NetDevice> (ngpon2Devs.Get(0));
    Ptr<Ngpon2OnuNetDevice> onuDevice = DynamicCast<Ngpon2OnuNetDevice, NetDevice> (ngpon2Devs.Get(i + 1));
    ngpon2Helper.AddOmciConnectionsForOnu (onuDevice, oltDevice);
  }
  //add xgem ports for server nodes connected to ONUs
  for(int i = 0; i < numberOfOnus; i++) {
    Address addr = uniInterfaces[i].GetAddress(1);
    Ptr<Ngpon2OltNetDevice> oltDevice = DynamicCast<Ngpon2OltNetDevice, NetDevice> (ngpon2Devs.Get(0));
    Ptr<Ngpon2OnuNetDevice> onuDevice = DynamicCast<Ngpon2OnuNetDevice, NetDevice> (ngpon2Devs.Get(i + 1));
    uint16_t allocId = ngpon2Helper.AddOneTcontForOnu (onuDevice, oltDevice);
    uint16_t upPortId = ngpon2Helper.AddOneUpstreamConnectionForOnu (onuDevice, oltDevice, allocId, addr);
    uint16_t downPortId = ngpon2Helper.AddOneDownstreamConnectionForOnu (onuDevice, oltDevice, addr); 
    NS_LOG_INFO("ONU-ID = "<<onuDevice->GetOnuId() << ";   ALLOC-ID = " << allocId << ";   UP-PORT-ID = " << upPortId << ";   DOWN-PORT-ID = " << downPortId << ";   Address:" << uniInterfaces[i].GetAddress(0));
  }
  
  // Routing
  Ipv4GlobalRoutingHelper::PopulateRoutingTables ();
}

void
NetSim::RunSim(int argc, char *argv[])
{
  NS_LOG_FUNCTION(this);
  
  // Command ---------------------------------------------
  CommandLine cmd;
  cmd.AddValue("ranSeed", "Seed of random value (default is pid)", ranSeed);
  //cmd.AddValue("numberOfRemotes", "Number of RHs (default is 1)", numberOfRemotes);
  cmd.AddValue("numberOfOnus", "Number of ONUs (default is 2)", numberOfOnus);
  cmd.AddValue("simTime", "Simulation time in seconds (default is 10.0 s)", simTime);
  cmd.AddValue("bufferTime", "Buffer time for ending simulation in seconds (default is 10.1 s)", bufferTime);
  cmd.AddValue("distance", "Distance between nodes (default is 50.0 m).", distance);
  cmd.AddValue("flowRate", "Flow rate (default is 10Mbps)", flowRate);
  cmd.AddValue("flowType", "Flow type (default is Constant)", flowType);
  cmd.AddValue("thLogType", "Log throughput dynamics per flow (default is true)", thLogType);
  cmd.AddValue("cwLogType", "Log current window per flow (default is false)", cwLogType);
  cmd.AddValue("ngpon2LogType", "Log xg-pon log (default is false)", ngpon2LogType);
  cmd.AddValue("confirmRoute", "Print routing table (default is false)", confirmRoute);
  cmd.Parse (argc, argv);
  
  Configure ();
  CreateNetworkTopology ();
  ConfigureMobility();
  ConfigureDataLinkLayer();
  ConfigureNetworkLayer ();
  
  // Install applications ---------------------------------------------
  for (int i = 0; i < numberOfOnus; i++) {
    SetOnOffApp(remoteNodes.Get(i), userNodes.Get(i), 0, simTime, "udp", flowRate, 1024, flowType, 1, 1, -1, -1, -1, -1);
    SetOnOffApp(userNodes.Get(i), remoteNodes.Get(i), 0, simTime, "udp", flowRate, 1024, flowType, -1, -1, -1, -1, -1, -1);
    
    //SetOnOffApp(remoteNodes.Get(i), userNodes.Get(i), 0, simTime, "udp", "2Mbps", 1024, "Exponential", 1, 1, -1, -1, -1, -1);
    //SetOnOffApp(remoteNodes.Get(i), userNodes.Get(i), 0, simTime, "tcp", "10Mbps", 1024, "Constant", -1, -1, -1, -1, -1, -1);
    //SetTcpBulkApp(remoteNodes.Get(i), userNodes.Get(i), 0, simTime, 0);
    //SetUdpEchoApp(userNodes.Get(i), remoteNodes.Get(i), 0, simTime, -1, 0.0001, 1024);
  }
  
  // Print route ---------------------------------------------
  if(confirmRoute == "true") {
    for (uint16_t i = 0; i < numberOfRemotes; i++) { std::cout << "remote " << i << std::endl; PrintRoutingTable (remoteNodes.Get(i));}
    std::cout << "olt 0" << std::endl; PrintRoutingTable (oltNodes.Get(0));
    for (uint16_t i = 0; i < numberOfOnus; i++) {std::cout << "onu " << i << std::endl; PrintRoutingTable (onuNodes.Get(i));}
    for (uint16_t i = 0; i < numberOfOnus; i++) {std::cout << "user " << i << std::endl; PrintRoutingTable (userNodes.Get(i));}
  }
  // Run simulation ---------------------------------------------
  PrintRunning();
  // Tracing stuff
  Ptr<Ngpon2OltNetDevice> oltDevice = DynamicCast<Ngpon2OltNetDevice, NetDevice> (ngpon2Devs.Get(0));
  ngpon2Helper.StartOltTrafficMonitor (oltDevice);
  for(int i = 0; i < numberOfOnus; i++) { 
    Ptr<Ngpon2OnuNetDevice> onuDevice = DynamicCast<Ngpon2OnuNetDevice, NetDevice> (ngpon2Devs.Get(i + 1));
    ngpon2Helper.StartOnuTrafficMonitor (onuDevice);
  }
  if(ngpon2LogType.compare("true") == 0) {
    std::string asciiFile = std::string(STATSFILE) + "ngpon2-log-ascii";
    std::string pcapFile = std::string(STATSFILE) + "ngpon2-log-pcap";
    ngpon2Helper.EnableAsciiAll(asciiFile);
    ngpon2Helper.EnablePcapAll(pcapFile);
  }
  monitor = flowmon.Install(remoteNodes);
  monitor = flowmon.Install(userNodes);
  Simulator::Stop (Seconds (simTime + bufferTime));
  Simulator::Run ();
  Ptr<Ipv4FlowClassifier> classifier = DynamicCast<Ipv4FlowClassifier> (flowmon.GetClassifier ());
  MonitorFlow(monitor, classifier);
  Simulator::Destroy ();
}

int 
main (int argc, char *argv[])
{
  NetSim sim;
  sim.RunSim(argc, argv);
  return 0;
}
