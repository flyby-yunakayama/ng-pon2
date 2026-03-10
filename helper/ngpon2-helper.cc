/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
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
#include <stdint.h>
#include <vector>

#include "ns3/log.h"

#include "ns3/ngpon2-channel.h"

#include "ns3/ngpon2-net-device.h"
#include "ns3/ngpon2-olt-net-device.h"
#include "ns3/ngpon2-onu-net-device.h"

#include "ns3/ngpon2-olt-xgem-engine.h"
#include "ns3/ngpon2-olt-framing-engine.h"
#include "ns3/ngpon2-olt-phy-adapter.h"
#include "ns3/ngpon2-olt-ploam-engine.h"
#include "ns3/ngpon2-olt-omci-engine.h"
#include "ns3/ngpon2-olt-conn-manager.h"
#include "ns3/ngpon2-olt-ds-scheduler.h"
#include "ns3/ngpon2-olt-dba-engine.h"
#include "ns3/ngpon2-olt-dwa-engine.h"
#include "ns3/ngpon2-olt-dba-monitor.h"
#include "ns3/ngpon2-olt-traffic-monitor.h"

#include "ns3/ngpon2-onu-xgem-engine.h"
#include "ns3/ngpon2-onu-framing-engine.h"
#include "ns3/ngpon2-onu-phy-adapter.h"
#include "ns3/ngpon2-onu-ploam-engine.h"
#include "ns3/ngpon2-onu-omci-engine.h"
#include "ns3/ngpon2-onu-conn-manager.h"
#include "ns3/ngpon2-onu-dba-engine.h"
#include "ns3/ngpon2-onu-dwa-engine.h"
#include "ns3/ngpon2-onu-us-scheduler.h"
#include "ns3/ngpon2-onu-traffic-monitor.h"

#include "ns3/ngpon2-fifo-queue.h"

#include "ns3/ngpon2-tcont-olt.h"
#include "ns3/ngpon2-tcont-onu.h"

#include "ngpon2-id-allocator-speed.h"
#include "ngpon2-id-allocator-flexible.h"

#include "ngpon2-helper.h"




NS_LOG_COMPONENT_DEFINE("Ngpon2Helper");

namespace ns3 {

Ngpon2Helper::Ngpon2Helper()
{
}

Ngpon2Helper::~Ngpon2Helper()
{
  delete m_idAllocator;
}




void 
Ngpon2Helper::InitializeObjectFactories (void)
{
  m_channelFactory.SetTypeId(m_configDb.m_channelTypeIdStr);

  //m_oltDbaEngineFactory.SetTypeId (m_configDb.m_oltDbaEngineTypeIdStr);
  m_oltDwaEngineFactory.SetTypeId (m_configDb.m_oltDwaEngineTypeIdStr);
  m_oltDsSchedulerEngineFactory.SetTypeId (m_configDb.m_oltDsSchedulerTypeIdStr);

  if(m_configDb.m_allocateIds4Speed)
  {
    m_oltConnManagerEngineFactory.SetTypeId (NGPON2_OLT_CONN_MANAGER_SPEED_TYPEID_STR);
    m_onuConnManagerEngineFactory.SetTypeId (NGPON2_ONU_CONN_MANAGER_SPEED_TYPEID_STR);
    m_idAllocator = new Ngpon2IdAllocatorSpeed(m_configDb.m_onuNetmaskLen);
  } else
  {
    m_oltConnManagerEngineFactory.SetTypeId (NGPON2_OLT_CONN_MANAGER_FLEXIBLE_TYPEID_STR);
    m_onuConnManagerEngineFactory.SetTypeId (NGPON2_ONU_CONN_MANAGER_FLEXIBLE_TYPEID_STR);
    m_idAllocator = new Ngpon2IdAllocatorFlexible(m_configDb.m_onuNetmaskLen);
  }

  m_onuUsSchedulerEngineFactory.SetTypeId (m_configDb.m_onuUsSchedulerTypeIdStr);

  m_queueFactory.SetTypeId(m_configDb.m_queueTypeIdStr);
  m_qosParametersFactory.SetTypeId(m_configDb.m_qosParametersTypeIdStr); 
}

void 
Ngpon2Helper::SetChannelAttribute (std::string n1, const AttributeValue &v1)
{
  m_channelFactory.Set (n1, v1);
}

void 
Ngpon2Helper::SetPhyAttribute (std::string n1, const AttributeValue &v1)
{
  //example --- Config::SetDefault ("ns3::Ngpon2Phy::DsLinkRate", UintegerValue(10000));
  Config::SetDefault(n1, v1);
}

void 
Ngpon2Helper::SetQueueAttribute (std::string n1, const AttributeValue &v1)
{
  m_queueFactory.Set (n1, v1);
}

void 
Ngpon2Helper::SetQosParametersAttribute (std::string n1, const AttributeValue &v1)
{
  m_qosParametersFactory.Set (n1, v1);
}




NetDeviceContainer Ngpon2Helper::Install (NodeContainer nodes)
{
  NetDeviceContainer deviceContainer;

  //Set channel attributes before the following call
  std::vector< Ptr<Ngpon2Channel> > ngpon2Channel;
  ngpon2Channel.clear();
  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    Ptr<Ngpon2Channel> channel = CreateNgpon2Channel (chId);
    ngpon2Channel.push_back(channel);
  }
  
  //Create olt device and add it to the node and channel
  Ptr<Ngpon2OltNetDevice> oltDevice = CreateNgpon2OltNetDeviceAndEngines ( );
  nodes.Get(0)->AddDevice(oltDevice);
  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    AttachOltToPonChannel (ngpon2Channel.at(chId), oltDevice);
  }
  deviceContainer.Add (oltDevice);
  
  //Create onu devices and add them to nodes and channel.
  for(uint32_t i = 1; i < nodes.GetN(); i++)
  {
    Ptr<Ngpon2OnuNetDevice> onuDevice = CreateNgpon2OnuNetDeviceAndEngines ( );
    nodes.Get(i)->AddDevice(onuDevice);
    for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
    {
      AttachOnuToPonChannel (ngpon2Channel.at(chId), onuDevice);
    }
    AddOnuToOlt (onuDevice, oltDevice);
    deviceContainer.Add (onuDevice);
    AttachBasicChannel(ngpon2Channel.at(0), oltDevice, onuDevice);
  }

  return deviceContainer;
}




std::string 
Ngpon2Helper::GetOnuAddressNetmask ()
{
  return GetIpAddressNetmask(m_configDb.m_onuNetmaskLen);
}
std::string 
Ngpon2Helper::GetOltAddressNetmask ()
{
  return GetIpAddressNetmask(m_configDb.m_oltNetmaskLen);
}




std::string 
Ngpon2Helper::GetIpAddressNetmask (uint8_t netmaskLen)
{
  uint64_t netmask = 1;

  for(uint8_t i=1; i<netmaskLen; i++)
  {
    netmask = netmask << 1;
    netmask = netmask | 0x01;
  }
  netmask = netmask << (32 - netmaskLen);

  std::ostringstream convertStream;   // stream used for the conversion

  uint16_t tmpByte = (netmask >> 24) & 0xff;
  convertStream << tmpByte << ".";
  tmpByte = (netmask >> 16) & 0xff;
  convertStream << tmpByte << ".";
  tmpByte = (netmask >> 8) & 0xff;
  convertStream << tmpByte << ".";
  tmpByte = netmask & 0xff;
  convertStream << tmpByte;

  std::string netmaskStr = convertStream.str(); // set 'Result' to the contents of the stream

  return netmaskStr;
}




std::string 
Ngpon2Helper::GetOnuIpAddressBase (Ptr<Ngpon2OnuNetDevice> onuDevice)
{
  NS_ASSERT_MSG((m_configDb.m_onuNetmaskLen > 20), "Onu network mask must be long enough to hold the first byte plus onu-id.");

  return GetIpAddressBase (m_configDb.m_addressFirstByteOnus, onuDevice->GetOnuId (), m_configDb.m_onuNetmaskLen);
}

std::string 
Ngpon2Helper::GetNgpon2IpAddressBase ( )
{
  NS_ASSERT_MSG((m_configDb.m_oltNetmaskLen < 20), "Ngpon2 network mask should be short enough so that all onus can get one address.");

  return GetIpAddressBase (m_configDb.m_addressFirstByteNgpon2, 0, m_configDb.m_oltNetmaskLen);
}

std::string 
Ngpon2Helper::GetIpAddressBase (uint16_t firstByte, uint16_t netid, uint8_t netmaskLen)
{
  uint64_t ipbase = firstByte << 24;
  uint64_t tmpInt = netid << (32 - netmaskLen);
  ipbase  = ipbase | tmpInt;

  std::ostringstream convertStream;   // stream used for the conversion

  uint16_t tmpByte = (ipbase >> 24) & 0xff;
  convertStream << tmpByte << ".";
  tmpByte = (ipbase >> 16) & 0xff;
  convertStream << tmpByte << ".";
  tmpByte = (ipbase >> 8) & 0xff;
  convertStream << tmpByte << ".";
  tmpByte = ipbase & 0xff;
  convertStream << tmpByte;

  std::string ipbaseStr = convertStream.str(); // set 'Result' to the contents of the stream

  return ipbaseStr;
}




uint16_t 
Ngpon2Helper::AddOneTcontForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice)
{
  uint16_t onuId = onuDevice->GetOnuId ( );
  uint16_t allocId = m_idAllocator->GetOneNewAllocId (onuId);

  AddOneTcontForOnu (onuDevice, oltDevice, allocId);

  return allocId;
}

uint16_t 
Ngpon2Helper::AddOneUpstreamConnectionForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, uint16_t allocId, const Address& addr)
{
  uint16_t onuId = onuDevice->GetOnuId ( );
  uint16_t portId = m_idAllocator->GetOneNewUpstreamPortId (onuId, addr);

  AddOneUpstreamConnectionForOnu (onuDevice, oltDevice, allocId, addr, portId);

  return portId;
}

uint16_t 
Ngpon2Helper::AddOneDownstreamConnectionForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, const Address& addr)
{
  uint16_t onuId = onuDevice->GetOnuId ( );
  uint16_t portId = m_idAllocator->GetOneNewDownstreamPortId (onuId, addr);

  AddOneDownstreamConnectionForOnu (onuDevice, oltDevice, addr, portId);

  return portId;
}

void 
Ngpon2Helper::AddOmciConnectionsForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice)
{
  uint16_t onuId = onuDevice->GetOnuId ( ) ;
  Address addr = onuDevice->GetAddress ( ) ;

  AddOneTcontForOnu (onuDevice, oltDevice, onuId);

  AddOneUpstreamConnectionForOnu (onuDevice, oltDevice, onuId, addr, onuId);

  AddOneDownstreamConnectionForOnu (onuDevice, oltDevice, addr, onuId);

  return;
}

uint16_t 
Ngpon2Helper::AddOneBroadcastDownstreamConnection (Ptr<Ngpon2OltNetDevice> oltDevice, const Address& addr)
{
  //Ptr<Ngpon2Channel> ch = DynamicCast<Ngpon2Channel, Channel> (oltDevice->GetChannel (chId));
  Ptr<Ngpon2Channel> ch = oltDevice->GetChannel (0);
  int num = ch->GetNOnuDevices ( );

  uint16_t portId = m_idAllocator->GetOneNewBroadcastDownstreamPortId (addr);

  Ptr<Ngpon2ConnectionSender> connSender = CreateObject<Ngpon2ConnectionSender> ( );
  Ptr<Ngpon2FifoQueue> txQueue = m_queueFactory.Create<ns3::Ngpon2FifoQueue> ( );
  Ptr<Ngpon2QosParameters> qosParameters = m_qosParametersFactory.Create<ns3::Ngpon2QosParameters> ( );

  connSender->SetDirection (Ngpon2Connection::DOWNSTREAM_CONN);
  connSender->SetBroadcast (true);
  connSender->SetXgemPort (portId);
  connSender->SetUpperLayerAddr (addr);
  connSender->SetQosParameters (qosParameters);
  connSender->SetNgpon2Queue (txQueue);

  Ptr<Ngpon2OltConnManager> connManager = oltDevice->GetConnManager ( );
  connManager->AddOneDsConn (connSender, true, 0);

  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    Ptr<Ngpon2OltDsScheduler> dsScheduler = oltDevice->GetDsScheduler (chId);
    dsScheduler->AddConnToScheduler (connSender);
  }

  for(int i = 0; i < num; i++)
  {
    Ptr<Ngpon2OnuNetDevice> onuDevice = DynamicCast<Ngpon2OnuNetDevice, PonNetDevice> (ch->GetOnuByIndex (i));

    Ptr<Ngpon2ConnectionReceiver> connReceiver = CreateObject<Ngpon2ConnectionReceiver> ( );
    Ptr<Ngpon2QosParameters> qosParameters2 = m_qosParametersFactory.Create<ns3::Ngpon2QosParameters> ( );
    qosParameters2->DeepCopy(qosParameters);
    connReceiver->SetDirection (Ngpon2Connection::DOWNSTREAM_CONN);
    connReceiver->SetBroadcast (true);
    connReceiver->SetXgemPort (portId);
    connReceiver->SetUpperLayerAddr (addr);
    connReceiver->SetQosParameters (qosParameters2);

    Ptr<Ngpon2OnuConnManager> onuConnManager = onuDevice->GetConnManager ( );
    onuConnManager->AddOneDsConn (connReceiver);
  }

  return portId;
}

void 
Ngpon2Helper::StartOltTrafficMonitor (Ptr<Ngpon2OltNetDevice> oltDevice)
{
  Ptr<Ngpon2OltTrafficMonitor> trafficMonitor = oltDevice->GetTrafficMonitor ( );
  trafficMonitor->StartMonitor ();
}

void 
Ngpon2Helper::StartOnuTrafficMonitor (Ptr<Ngpon2OnuNetDevice> onuDevice)
{
  Ptr<Ngpon2OnuTrafficMonitor> trafficMonitor = onuDevice->GetTrafficMonitor ( );
  trafficMonitor->StartMonitor ();
}




void 
Ngpon2Helper::EnablePcapInternal (std::string prefix, Ptr<NetDevice> nd, bool promiscuous, bool explicitFilename)
{
  //
  // All of the Pcap enable functions vector through here including the ones
  // that are wandering through all of devices on perhaps all of the nodes in
  // the system.  We can only deal with devices of type PointToPointNetDevice.
  //
  Ptr<Ngpon2NetDevice> device = nd->GetObject<Ngpon2NetDevice> ();
  if (device == 0)
    {
      NS_LOG_INFO ("Ngpon2Helper::EnablePcapInternal(): Device " << device << " not of type ns3::Ngpon2NetDevice");
      return;
    }

  PcapHelper pcapHelper;

  std::string filename;
  if (explicitFilename)
    {
      filename = prefix;
    }
  else
    {
      filename = pcapHelper.GetFilenameFromDevice (prefix, device);
    }

  Ptr<PcapFileWrapper> file = pcapHelper.CreateFile (filename, std::ios::out, 
                                                     PcapHelper::DLT_RAW);
  pcapHelper.HookDefaultSink<Ngpon2NetDevice> (device, "PromiscSniffer", file);
}




void 
Ngpon2Helper::EnableAsciiInternal (
  Ptr<OutputStreamWrapper> stream, 
  std::string prefix, 
  Ptr<NetDevice> nd,
  bool explicitFilename)
{
  //
  // All of the ascii enable functions vector through here including the ones
  // that are wandering through all of devices on perhaps all of the nodes in
  // the system.  We can only deal with devices of type PointToPointNetDevice.
  //
  Ptr<Ngpon2NetDevice> device = nd->GetObject<Ngpon2NetDevice> ();
  if (device == 0)
    {
      NS_LOG_INFO ("Ngpon2Helper::EnableAsciiInternal(): Device " << device << 
                   " not of type ns3::Ngpon2tNetDevice");
      return;
    }

  //
  // Our default trace sinks are going to use packet printing, so we have to 
  // make sure that is turned on.
  //
  Packet::EnablePrinting ();

  //
  // If we are not provided an OutputStreamWrapper, we are expected to create 
  // one using the usual trace filename conventions and do a Hook*WithoutContext
  // since there will be one file per context and therefore the context would
  // be redundant.
  //
  if (stream == 0)
    {
      //
      // Set up an output stream object to deal with private ofstream copy 
      // constructor and lifetime issues.  Let the helper decide the actual
      // name of the file given the prefix.
      //
      AsciiTraceHelper asciiTraceHelper;

      std::string filename;
      if (explicitFilename)
        {
          filename = prefix;
        }
      else
        {
          filename = asciiTraceHelper.GetFilenameFromDevice (prefix, device);
        }

      Ptr<OutputStreamWrapper> theStream = asciiTraceHelper.CreateFileStream (filename);

      //
      // The "+", '-', and 'd' events are driven by trace sources actually in the
      // transmit queue.
      //
      asciiTraceHelper.HookDefaultEnqueueSinkWithoutContext<Ngpon2NetDevice> (device, "Enqueue", theStream);
      asciiTraceHelper.HookDefaultDropSinkWithoutContext<Ngpon2NetDevice> (device, "Drop", theStream);
      asciiTraceHelper.HookDefaultDequeueSinkWithoutContext<Ngpon2NetDevice> (device, "Dequeue", theStream);


      return;
    }

  //
  // If we are provided an OutputStreamWrapper, we are expected to use it, and
  // to providd a context.  We are free to come up with our own context if we
  // want, and use the AsciiTraceHelper Hook*WithContext functions, but for 
  // compatibility and simplicity, we just use Config::Connect and let it deal
  // with the context.
  //
  // Note that we are going to use the default trace sinks provided by the 
  // ascii trace helper.  There is actually no AsciiTraceHelper in sight here,
  // but the default trace sinks are actually publicly available static 
  // functions that are always there waiting for just such a case.
  //
  uint32_t nodeid = nd->GetNode ()->GetId ();
  uint32_t deviceid = nd->GetIfIndex ();
  std::ostringstream oss;

  oss << "/NodeList/" << nodeid << "/DeviceList/" << deviceid << "/$ns3::Ngpon2NetDevice/Enqueue";
  Config::Connect (oss.str (), MakeBoundCallback (&AsciiTraceHelper::DefaultEnqueueSinkWithContext, stream));

  oss.str ("");
  oss << "/NodeList/" << nodeid << "/DeviceList/" << deviceid << "/$ns3::Ngpon2NetDevice/Dequeue";
  Config::Connect (oss.str (), MakeBoundCallback (&AsciiTraceHelper::DefaultDequeueSinkWithContext, stream));

  oss.str ("");
  oss << "/NodeList/" << nodeid << "/DeviceList/" << deviceid << "/$ns3::Ngpon2NetDevice/Drop";
  Config::Connect (oss.str (), MakeBoundCallback (&AsciiTraceHelper::DefaultDropSinkWithContext, stream));

}




Ptr<Ngpon2Channel> 
Ngpon2Helper::CreateNgpon2Channel (uint8_t channelId)
{
  Ptr<Ngpon2Channel> ch = m_channelFactory.Create<ns3::Ngpon2Channel> ();
  ch->SetChannelId(channelId);
  return ch;
}

Ptr<Ngpon2OltNetDevice> 
Ngpon2Helper::CreateNgpon2OltNetDeviceAndEngines (void)
{
  Ptr<Ngpon2OltNetDevice> oltDevice = CreateObject<Ngpon2OltNetDevice>();

  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    Ptr<Ngpon2OltXgemEngine> xgemEngine = CreateObject<Ngpon2OltXgemEngine>();
    oltDevice->SetXgemEngine (xgemEngine);
    xgemEngine->SetNgpon2OltNetDevice (oltDevice);
    xgemEngine->SetChannelId (chId);

    Ptr<Ngpon2OltFramingEngine> framingEngine = CreateObject<Ngpon2OltFramingEngine>();
    oltDevice->SetFramingEngine (framingEngine);
    framingEngine->SetNgpon2OltNetDevice (oltDevice);
    framingEngine->SetChannelId (chId);

    //Create Phy-adapter and set PON-ID.
    Ptr<Ngpon2OltPhyAdapter> phyAdapter = CreateObject<Ngpon2OltPhyAdapter>();
    oltDevice->SetPhyAdapter (phyAdapter);
    phyAdapter->SetNgpon2OltNetDevice (oltDevice);
    phyAdapter->SetPonid (m_configDb.m_ponId + chId);
    phyAdapter->SetChannelId (chId);
  }

  Ptr<Ngpon2Phy> commonPhy = CreateObject<Ngpon2Phy>();
  oltDevice->SetNgpon2Phy (commonPhy);

  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    Ptr<Ngpon2OltOmciEngine> omciEngine = CreateObject<Ngpon2OltOmciEngine>();
    oltDevice->SetOmciEngine (omciEngine);
    omciEngine->SetNgpon2OltNetDevice (oltDevice);
    omciEngine->SetChannelId (chId);

    Ptr<Ngpon2OltPloamEngine> ploamEngine = CreateObject<Ngpon2OltPloamEngine>();
    oltDevice->SetPloamEngine (ploamEngine);
    ploamEngine->SetNgpon2OltNetDevice (oltDevice);
    ploamEngine->SetChannelId (chId);

    //Create the other engines that may have different sub-classes.
    m_oltDbaEngineFactory.SetTypeId (m_configDb.m_oltDbaEngineTypeIdStr[chId]); // per channel DBA engine
    Ptr<Ngpon2OltDbaEngine> dbaEngine = m_oltDbaEngineFactory.Create<ns3::Ngpon2OltDbaEngine> ();
    oltDevice->SetDbaEngine (dbaEngine);
    dbaEngine->SetNgpon2OltNetDevice (oltDevice);
    dbaEngine->SetChannelId (chId);

    Ptr<Ngpon2OltDsScheduler> dsScheduler = m_oltDsSchedulerEngineFactory.Create<ns3::Ngpon2OltDsScheduler> ();
    oltDevice->SetDsScheduler (dsScheduler);
    dsScheduler->SetNgpon2OltNetDevice (oltDevice);
    dsScheduler->SetChannelId (chId);
  }

  Ptr<Ngpon2OltConnManager> connManager = m_oltConnManagerEngineFactory.Create<ns3::Ngpon2OltConnManager> ();
  oltDevice->SetConnManager (connManager);
  connManager->SetNgpon2OltNetDevice (oltDevice);
  connManager->SetOnuNetmaskLen (m_configDb.m_onuNetmaskLen);

  Ptr<Ngpon2OltTrafficMonitor> trafficMonitor = CreateObject<Ngpon2OltTrafficMonitor>();
  oltDevice->SetTrafficMonitor (trafficMonitor);
  trafficMonitor->SetNgpon2OltNetDevice (oltDevice);
  trafficMonitor->AddChannelForMonitor (NUMBER_OF_CHANNEL);
  
  //Create the DWA engine
  Ptr<Ngpon2OltDwaEngine> dwaEngine = m_oltDwaEngineFactory.Create<ns3::Ngpon2OltDwaEngine> ();
  dwaEngine->SetNumChannel (NUMBER_OF_CHANNEL);
  oltDevice->SetDwaEngine (dwaEngine);
  dwaEngine->SetNgpon2OltNetDevice (oltDevice);
  dwaEngine->JudgeTuningPeriodically ();
  
  Ptr<Ngpon2OltDbaMonitor> dbaMonitor = CreateObject<Ngpon2OltDbaMonitor>();
  oltDevice->SetDbaMonitor (dbaMonitor);
  dbaMonitor->SetNgpon2OltNetDevice (oltDevice);
  dbaMonitor->InitializeFile (NUMBER_OF_CHANNEL);
  
  Ptr<Ngpon2OltDwaMonitor> dwaMonitor = CreateObject<Ngpon2OltDwaMonitor>();
  oltDevice->SetDwaMonitor (dwaMonitor);
  dwaMonitor->SetNgpon2OltNetDevice (oltDevice);
  dwaMonitor->InitializeFile (NUMBER_OF_CHANNEL);
  
  return oltDevice;
}

Ptr<Ngpon2OnuNetDevice> 
Ngpon2Helper::CreateNgpon2OnuNetDeviceAndEngines (void)
{
  Ptr<Ngpon2OnuNetDevice> onuDevice = CreateObject<Ngpon2OnuNetDevice>();
  uint16_t onuId = m_idAllocator->GetOneNewOnuId ();
  onuDevice->SetOnuId (onuId);

  Ptr<Ngpon2OnuXgemEngine> xgemEngine = CreateObject<Ngpon2OnuXgemEngine>();
  onuDevice->SetXgemEngine (xgemEngine);
  xgemEngine->SetNgpon2OnuNetDevice (onuDevice);

  Ptr<Ngpon2OnuFramingEngine> framingEngine = CreateObject<Ngpon2OnuFramingEngine>();
  onuDevice->SetFramingEngine (framingEngine);
  framingEngine->SetNgpon2OnuNetDevice (onuDevice);

  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    Ptr<Ngpon2OnuPhyAdapter> phyAdapter = CreateObject<Ngpon2OnuPhyAdapter>();
    onuDevice->SetPhyAdapter (phyAdapter);
    phyAdapter->SetNgpon2OnuNetDevice (onuDevice);
    phyAdapter->SetPonid (m_configDb.m_ponId + chId);
    phyAdapter->SetChannelId (chId);
  }

  Ptr<Ngpon2Phy> commonPhy = CreateObject<Ngpon2Phy>();
  onuDevice->SetNgpon2Phy (commonPhy);

  Ptr<Ngpon2OnuOmciEngine> omciEngine = CreateObject<Ngpon2OnuOmciEngine>();
  onuDevice->SetOmciEngine (omciEngine);
  omciEngine->SetNgpon2OnuNetDevice (onuDevice);

  //////////////////////////////Create PloamEngine and the corresponding LinkInfo
  Ptr<Ngpon2OnuPloamEngine> ploamEngine = CreateObject<Ngpon2OnuPloamEngine>();
  onuDevice->SetPloamEngine (ploamEngine);
  ploamEngine->SetNgpon2OnuNetDevice (onuDevice);
  
  Ptr<Ngpon2LinkInfo> linkInfo = CreateObject<Ngpon2LinkInfo>();
  ploamEngine->SetLinkInfo (linkInfo);
  linkInfo->SetOnuId (onuId);

  Ptr<Ngpon2Key> key1 = CreateObject<Ngpon2Key>();
  Ptr<Ngpon2Key> key2 = CreateObject<Ngpon2Key>();
  linkInfo->AddNewDsKey (key1, 0);
  linkInfo->AddNewUsKey (key2, 0);  
  linkInfo->SetCurrentDsKeyIndex (0);
  linkInfo->SetCurrentUsKeyIndex (0);

  //In the future, profile may depend on propagation delay (distance)
  Ptr<Ngpon2BurstProfile> profile = CreateObject<Ngpon2BurstProfile>();
  profile->SetPreambleLen (m_configDb.m_profilePreambleLen);
  profile->SetDelimiterLen (m_configDb.m_profileDelimiterLen);
  profile->SetFec (m_configDb.m_profileFec);

  linkInfo->AddNewProfile (profile, 0);
  linkInfo->SetCurrentProfileIndex (0);
  //////////////////////////////End of PloamEngine Configuration

  Ptr<Ngpon2OnuDbaEngine> dbaEngine = CreateObject<Ngpon2OnuDbaEngine> ();
  onuDevice->SetDbaEngine (dbaEngine);
  dbaEngine->SetNgpon2OnuNetDevice (onuDevice);

  Ptr<Ngpon2OnuConnManager> connManager = m_onuConnManagerEngineFactory.Create<ns3::Ngpon2OnuConnManager> ();
  onuDevice->SetConnManager (connManager);
  connManager->SetNgpon2OnuNetDevice (onuDevice);
  connManager->SetOnuNetmaskLen (m_configDb.m_onuNetmaskLen);

  //Create the DWA engine
  Ptr<Ngpon2OnuDwaEngine> dwaEngine = CreateObject<Ngpon2OnuDwaEngine> ();
  dwaEngine->SetNumChannel (NUMBER_OF_CHANNEL);
  onuDevice->SetDwaEngine (dwaEngine);
  dwaEngine->SetNgpon2OnuNetDevice (onuDevice);

  Ptr<Ngpon2OnuDbaMonitor> dbaMonitor = CreateObject<Ngpon2OnuDbaMonitor>();
  onuDevice->SetDbaMonitor (dbaMonitor);
  dbaMonitor->SetNgpon2OnuNetDevice (onuDevice);
  dbaMonitor->InitializeFile ();

  Ptr<Ngpon2OnuDwaMonitor> dwaMonitor = CreateObject<Ngpon2OnuDwaMonitor>();
  onuDevice->SetDwaMonitor (dwaMonitor);
  dwaMonitor->SetNgpon2OnuNetDevice (onuDevice);
  dwaMonitor->InitializeFile ();

  Ptr<Ngpon2OnuTrafficMonitor> trafficMonitor = CreateObject<Ngpon2OnuTrafficMonitor>();
  onuDevice->SetTrafficMonitor (trafficMonitor);
  trafficMonitor->SetNgpon2OnuNetDevice (onuDevice);
  trafficMonitor->AddChannelForMonitor (NUMBER_OF_CHANNEL);
  
  return onuDevice;
}




void 
Ngpon2Helper::AttachOltToPonChannel (Ptr<Ngpon2Channel> ch, Ptr<Ngpon2OltNetDevice> oltDevice)
{
  ch->SetOlt (oltDevice);
  oltDevice->SetWdmChannel (ch);
}

void 
Ngpon2Helper::AttachOnuToPonChannel (Ptr<Ngpon2Channel> ch, Ptr<Ngpon2OnuNetDevice> onuDevice)
{
  uint16_t chIndex = ch->AddOnu (onuDevice);
  onuDevice->SetWdmChannel (ch);
  onuDevice->SetChannelIndex (chIndex);

  //////////////////////Currently, we assume that all onus have the same propagation delay.
  //////////////////////In the future, propagation delay may be generated randomly.
  
  //uint32_t propDelay = ch->GetLogicOneWayDelay ();
  //ch->SetOnuPropagationDelay (chIndex, propDelay);
  //Ptr<Ngpon2LinkInfo> linkInfo = onuDevice->GetPloamEngine()->GetLinkInfo();
  //linkInfo->SetEqualizeDelay (0); //LogicOneWayDelay - OnuPropagationDelay; 

  uint32_t zeroDistanceEqualizationDelay = ch->GetLogicOneWayDelay()*2; // Teqd
  uint32_t propDelay = zeroDistanceEqualizationDelay /2;
  // Currently, propDelay is set as the same value. 2016/01/24 yasunaga
  ch->SetOnuPropagationDelay (chIndex, propDelay);
  Ptr<Ngpon2LinkInfo> linkInfo = onuDevice->GetPloamEngine()->GetLinkInfo();
  linkInfo->SetEqualizeDelay (zeroDistanceEqualizationDelay - 2*propDelay); 
  // G.989.3 states that EqD = Teqd - RTD. 2016/01/24 yasunaga
}

void 
Ngpon2Helper::AddOnuToOlt (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice)
{
  uint16_t onuId = onuDevice->GetOnuId();

  Ptr<Ngpon2OltConnManager> oltConnManager = oltDevice->GetConnManager ( );
  Ptr<Ngpon2OltConnPerOnu> onu4Conns = CreateObject<Ngpon2OltConnPerOnu> ( );
  onu4Conns->SetOnuId (onuId);
  oltConnManager->AddOneOnu4Conns (onu4Conns);  //add based on onu-id

  Ptr<Ngpon2LinkInfo> linkInfo = CreateObject<Ngpon2LinkInfo> ( );
  Ptr<Ngpon2LinkInfo> linkInfo2 = onuDevice->GetPloamEngine()->GetLinkInfo();
  linkInfo->DeepCopy(linkInfo2);
  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    Ptr<Ngpon2OltPloamEngine> oltPloamEngine = oltDevice->GetPloamEngine (chId);
    oltPloamEngine->AddLinkInfo (linkInfo, onuId);
  }
}

void 
Ngpon2Helper::AttachBasicChannel (Ptr<Ngpon2Channel> ngpon2Ch, Ptr<Ngpon2OltNetDevice> oltDevice, Ptr<Ngpon2OnuNetDevice> onuDevice)
{
  const Ptr<PonChannel>& ch = DynamicCast<PonChannel, Ngpon2Channel>(ngpon2Ch);
  oltDevice->SetChannel (ch);
  onuDevice->SetChannel (ch);
}




void 
Ngpon2Helper::AddOneTcontForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, uint16_t allocId)
{
  uint16_t onuId = onuDevice->GetOnuId ( );

  Ptr<Ngpon2TcontOlt> tcontOlt = CreateObject<Ngpon2TcontOlt> ( );
  tcontOlt->SetOnuId (onuId);
  tcontOlt->SetAllocId(allocId);

  Ptr<Ngpon2OltConnManager> connManager = oltDevice->GetConnManager ( );
  connManager->AddOneUsTcont (tcontOlt, onuId);

  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    Ptr<Ngpon2OltDbaEngine> dbaEngine = oltDevice->GetDbaEngine (chId);
    dbaEngine->AddTcontToDbaEngine (tcontOlt);
  }

  Ptr<Ngpon2OltDwaEngine> oltDwaEngine = oltDevice->GetDwaEngine ( );
  oltDwaEngine->AddTcontToDwaEngine (tcontOlt);
  uint8_t enChId = oltDwaEngine->AllocateInitialChannelToTcont (tcontOlt);

  Ptr<Ngpon2OnuDwaEngine> onuDwaEngine = onuDevice->GetDwaEngine ( );
  const Ptr<Ngpon2Channel>& onuEnChannel = onuDevice->GetChannel (enChId);
  onuDwaEngine->SetEnabledChannel (onuEnChannel);

  Ptr<Ngpon2TcontOnu> tcontOnu = CreateObject<Ngpon2TcontOnu>();
  tcontOnu->SetOnuId (onuId);
  tcontOnu->SetAllocId(allocId);
  Ptr<Ngpon2OnuUsScheduler> usScheduler = m_onuUsSchedulerEngineFactory.Create<ns3::Ngpon2OnuUsScheduler> ( );
  usScheduler->SetTcontOnu(tcontOnu);
  usScheduler->SetDwaEngine(onuDwaEngine);
  tcontOnu->SetOnuUsScheduler(usScheduler);

  Ptr<Ngpon2OnuConnManager> onuConnManager = onuDevice->GetConnManager ( );
  onuConnManager->AddOneUsTcont (tcontOnu);
}

void 
Ngpon2Helper::AddOneUpstreamConnectionForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, uint16_t allocId, const Address& addr, uint16_t portId)
{
  uint16_t onuId = onuDevice->GetOnuId ( );

  Ptr<Ngpon2ConnectionSender> connSender = CreateObject<Ngpon2ConnectionSender> ( );
  Ptr<Ngpon2FifoQueue> txQueue = m_queueFactory.Create<ns3::Ngpon2FifoQueue> ( );
  Ptr<Ngpon2QosParameters> qosParameters = m_qosParametersFactory.Create<ns3::Ngpon2QosParameters> ( );

  connSender->SetDirection (Ngpon2Connection::UPSTREAM_CONN);
  connSender->SetBroadcast (false);
  connSender->SetXgemPort (portId);
  connSender->SetAllocId (allocId);
  connSender->SetOnuId (onuId);
  connSender->SetUpperLayerAddr (addr);
  connSender->SetQosParameters (qosParameters);
  connSender->SetNgpon2Queue (txQueue);

  Ptr<Ngpon2OnuConnManager> onuConnManager = onuDevice->GetConnManager ( );
  onuConnManager->AddOneUsConn (connSender, allocId);

  Ptr<Ngpon2ConnectionReceiver> connReceiver = CreateObject<Ngpon2ConnectionReceiver> ( );
  Ptr<Ngpon2QosParameters> qosParameters2 = m_qosParametersFactory.Create<ns3::Ngpon2QosParameters> ( );
  qosParameters2->DeepCopy(qosParameters);
  connReceiver->SetDirection (Ngpon2Connection::UPSTREAM_CONN);
  connReceiver->SetBroadcast (false);
  connReceiver->SetXgemPort (portId);
  connReceiver->SetAllocId (allocId);
  connReceiver->SetOnuId (onuId);
  connReceiver->SetUpperLayerAddr (addr);
  connReceiver->SetQosParameters (qosParameters2);

  Ptr<Ngpon2OltConnManager> connManager = oltDevice->GetConnManager ( );
  connManager->AddOneUsConn (connReceiver, allocId);
  
  Ptr<Ngpon2OltTrafficMonitor> oltTrafficMonitor = oltDevice->GetTrafficMonitor ( );
  oltTrafficMonitor->AddUsConnectionForMonitor (allocId, onuId);
  
  Ptr<Ngpon2OnuTrafficMonitor> onuTrafficMonitor = onuDevice->GetTrafficMonitor ( );
  onuTrafficMonitor->AddUsConnectionForMonitor (allocId);
}

void 
Ngpon2Helper::AddOneDownstreamConnectionForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, const Address& addr, uint16_t portId)
{
  uint16_t onuId = onuDevice->GetOnuId ( );

  Ptr<Ngpon2ConnectionSender> connSender = CreateObject<Ngpon2ConnectionSender> ( );
  Ptr<Ngpon2FifoQueue> txQueue = m_queueFactory.Create<ns3::Ngpon2FifoQueue> ( );
  Ptr<Ngpon2QosParameters> qosParameters = m_qosParametersFactory.Create<ns3::Ngpon2QosParameters> ( );

  connSender->SetDirection (Ngpon2Connection::DOWNSTREAM_CONN);
  connSender->SetBroadcast (false);
  connSender->SetXgemPort (portId);
  connSender->SetOnuId (onuId);
  connSender->SetUpperLayerAddr (addr);
  connSender->SetQosParameters (qosParameters);
  connSender->SetNgpon2Queue (txQueue);

  Ptr<Ngpon2OltConnManager> connManager = oltDevice->GetConnManager ( );
  connManager->AddOneDsConn (connSender, false, onuId);

  for(uint8_t chId = 0; chId < NUMBER_OF_CHANNEL; chId++)
  {
    Ptr<Ngpon2OltDsScheduler> dsScheduler = oltDevice->GetDsScheduler (chId);
    dsScheduler->AddConnToScheduler (connSender);
  }

  Ptr<Ngpon2ConnectionReceiver> connReceiver = CreateObject<Ngpon2ConnectionReceiver> ( );
  Ptr<Ngpon2QosParameters> qosParameters2 = m_qosParametersFactory.Create<ns3::Ngpon2QosParameters> ( );
  qosParameters2->DeepCopy(qosParameters);
  connReceiver->SetDirection (Ngpon2Connection::DOWNSTREAM_CONN);
  connReceiver->SetBroadcast (false);
  connReceiver->SetXgemPort (portId);
  connReceiver->SetOnuId (onuId);
  connReceiver->SetUpperLayerAddr (addr);
  connReceiver->SetQosParameters (qosParameters2);

  Ptr<Ngpon2OnuConnManager> onuConnManager = onuDevice->GetConnManager ( );
  onuConnManager->AddOneDsConn (connReceiver);
  
  Ptr<Ngpon2OltTrafficMonitor> oltTrafficMonitor = oltDevice->GetTrafficMonitor ( );
  oltTrafficMonitor->AddDsConnectionForMonitor (portId, onuId);
  
  Ptr<Ngpon2OnuTrafficMonitor> onuTrafficMonitor = onuDevice->GetTrafficMonitor ( );
  onuTrafficMonitor->AddDsConnectionForMonitor (portId);
}




}//namespace ns3
