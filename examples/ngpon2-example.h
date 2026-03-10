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

#ifndef __ngpon2example_H_INCLUDED__
#define __ngpon2example_H_INCLUDED__

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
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

using namespace ns3;

#define TH_INTERVAL  0.1  // time interval in seconds for measurement throughput
#define CW_INTERVAL  0.2  // time interval in seconds for measurement cwnd
#define RAN_START_MIN  0.000  // min time in seconds for waiting time for traffic start
#define RAN_START_MAX  0.000  // max time in seconds for waiting time for traffic start
#define PORT  50000  // default port number
#define NUM_UNI  32  // max number of ONU-UNI
#define STATSFILE  "/"

class NetSim {
  public :
  NetSim();
  ~NetSim();
  
  void RunSim (int, char **);
  
  private :
  void Configure();
  void CreateNetworkTopology();
  void ConfigureMobility();
  void ConfigureDataLinkLayer();
  void ConfigureNetworkLayer ();
  
  void PrintRunning();
  void PrintRoutingTable (Ptr<Node> n);
  void MonitorFlow(Ptr<FlowMonitor> monitor, Ptr<Ipv4FlowClassifier> classifier);
  
  void SetTcpBulkApp(Ptr <Node> src, Ptr <Node> dst, double start, double end, uint32_t maxbytes);
  void SetOnOffApp(Ptr <Node> src, Ptr <Node> dst, double start, double end, std::string prt, std::string rate, uint32_t psize, std::string type, double p1, double p2, double p3, double p4, double p5, double p6);
  void SetUdpEchoApp(Ptr <Node> src, Ptr <Node> dst, double start, double end, uint32_t maxpackets, double interval, uint32_t psize);
  OnOffHelper SetOnOffAttribute(OnOffHelper onoff, Address remoteAddr, std::string rate, uint32_t psize, std::string type, double p1, double p2, double p3, double p4, double p5, double p6);
  
  void StartAppTrace(ApplicationContainer srcapp, ApplicationContainer sinkapp, std::string prt, std::string apptype, double start);
  void TraceThroughput (Ptr<Application>, Ptr<OutputStreamWrapper>, uint32_t fid, uint32_t oldTotalBytes);
  static void CwndTracer (Ptr<OutputStreamWrapper>, uint32_t, uint32_t);
  static void BulkCwndTraceHandler (Ptr<Application>, Ptr<OutputStreamWrapper>);
  static void OnOffCwndTraceHandler (Ptr<Application> app, Ptr<OutputStreamWrapper> stream);
  static void BulkEventWrapper (Ptr<Application>, Ptr<OutputStreamWrapper>);
  static void OnOffEventWrapper (Ptr<Application>, Ptr<OutputStreamWrapper>);
  
  void StartQueueTrace (Ptr<NetDevice> dev, std::string type);
  void TraceQueue (int qid, Ptr<Queue> queue, Ptr<OutputStreamWrapper> stream, std::string type);
  
  FlowMonitorHelper flowmon;
  Ptr<FlowMonitor> monitor;
  
  Ngpon2Helper ngpon2Helper;
  
  InternetStackHelper internet;
  Ipv4AddressHelper addressHelper;
  Ipv4Address addr;
  Ipv4StaticRoutingHelper ipv4RoutingHelper;
  
  NodeContainer remoteNodes;
  NodeContainer oltNodes;
  NodeContainer onuNodes;
  NodeContainer ngpon2Nodes;
  NodeContainer userNodes;
  
  NetDeviceContainer sniDevs[NUM_UNI];
  NetDeviceContainer ngpon2Devs;
  NetDeviceContainer uniDevs[NUM_UNI];
  
  Ipv4InterfaceContainer sniInterfaces[NUM_UNI];
  Ipv4InterfaceContainer ngpon2Interfaces;
  Ipv4InterfaceContainer uniInterfaces[NUM_UNI];
  
  uint32_t ranSeed; // seed for random variable
  uint32_t flowId; // default flow id
  uint32_t queueId; // default queue id
  uint16_t numberOfRemotes; // number of remote hosts
  uint16_t numberOfOnus; // number of onus
  double simTime; // simulation time [s]
  double bufferTime; // buffer time for ending simulation [s]
  double distance; // [m]
  std::string flowRate; // flow rate
  std::string flowType; // flow type
  std::string thLogType; // throughput logging
  std::string cwLogType; // current window logging
  std::string ngpon2LogType; // ngpon2 logging
  std::string confirmRoute; // confirm routing table
};

#endif
