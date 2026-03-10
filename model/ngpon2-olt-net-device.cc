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
#include <iostream>

#include "ns3/simulator.h"
#include "ns3/log.h"
#include "ns3/ipv4-address.h"
#include "ns3/ipv4-header.h"

#include "ngpon2-olt-net-device.h"
#include "pon-channel.h"


//to support pool allocation
#include "ngpon2-ds-frame.h"
#include "ngpon2-olt-dba-per-burst-info.h"
#include "ngpon2-service-record.h"
#include "ngpon2-us-burst.h"
#include "ngpon2-fs-bw-allocation.h"
#include "ngpon2-fs-bwmap.h"
#include "ngpon2-fs-dbru.h"
#include "ngpon2-fs-ploam.h"
#include "ngpon2-fs-us-allocation.h"
#include "ngpon2-xgem-frame.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltNetDevice");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltNetDevice);

TypeId 
Ngpon2OltNetDevice::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltNetDevice")
    .SetParent<Ngpon2NetDevice> ()
    .AddConstructor<Ngpon2OltNetDevice> ()
    .AddTraceSource ("PhyTxEnd",
        "Trace source indicating a packet has been completely transmitted by the device",
        MakeTraceSourceAccessor (&Ngpon2OltNetDevice::m_phyTxEndTrace))
    .AddTraceSource ("PhyRxEnd",
        "Trace source indicating a packet has been completely received by the device",
        MakeTraceSourceAccessor (&Ngpon2OltNetDevice::m_phyRxEndTrace))
  ;
  return tid;
}

TypeId 
Ngpon2OltNetDevice::GetInstanceTypeId (void) const
{
  return GetTypeId();
}




Ngpon2OltNetDevice::Ngpon2OltNetDevice () : Ngpon2NetDevice()
{
  //The engines should be configured with the helper.
}
Ngpon2OltNetDevice::~Ngpon2OltNetDevice ()
{
  //release the memory in the pools
  Ngpon2DsFrame::DisablePoolAllocation();
  Ngpon2UsBurst::DisablePoolAllocation();
  Ngpon2FsUsAllocation::DisablePoolAllocation();
  Ngpon2XgemFrame::DisablePoolAllocation();

  Ngpon2OltDbaPerBurstInfo::DisablePoolAllocation();
  Ngpon2FsBwmap::DisablePoolAllocation();
  Ngpon2FsBwAllocation::DisablePoolAllocation();
  Ngpon2FsDbru::DisablePoolAllocation();

  Ngpon2FsPloam::DisablePoolAllocation();
  Ngpon2ServiceRecord::DisablePoolAllocation();
}




void 
Ngpon2OltNetDevice::ReceivePonFrameFromChannel (const Ptr<PonFrame>& frame)
{
  NS_LOG_FUNCTION(this);

  Time now = Simulator::Now();

  const Ptr<Ngpon2UsBurst>& usBurst = DynamicCast<Ngpon2UsBurst, PonFrame>(frame);
  uint8_t channelId = usBurst->GetChannelId();
  if(m_oltTrafficMonitor->GetMonitorFlag()) m_oltTrafficMonitor->MonitorUlRxBurst(channelId, usBurst->GetFsUsBurst().GetHeader().GetOnuId(), usBurst->GetSerializedSize ());

  //get the burst profile used by this burst based on the bwmap history maintained by dba engine and the time that this burst is received
  uint16_t onuId = usBurst->GetFsUsBurst().GetHeader().GetOnuId(); // for DWA
  const Ptr<Ngpon2BurstProfile>& profile = m_oltDbaEngine.at(channelId)->GetProfile4BurstFromChannel(now.GetNanoSeconds(), onuId);

  //PHY+PHY-Adaptation sub-layer
  m_oltPhyAdapter.at(channelId)->ProcessNgpon2UsBurstFromChannel(usBurst, profile);

  //Framing sub-layer
  //Since the burst may contain multiple lists of packets for different T-CONTs, 
  //framing engine will call XGEM engine for Service-Adaptation sub-layer multiple times to process these payloads.
  //Thus, Ngpon2OltNetDevice does not call XGEM engine here. 
  //If we let framing engine put all payloads into a list and return back, we will lose the boundary of T-CONTs.
  m_oltFramingEngine.at(channelId)->ParseFsUpstreamBurst(usBurst->GetFsUsBurst());

  return;
}




bool 
Ngpon2OltNetDevice::DoSend (const Ptr<Packet>& packet, const Address& dest, uint16_t protocolNumber)
{
  NS_LOG_FUNCTION(this);

  //NS_LOG_FUNCTION ("In Olt Netdevice Send: "<<packet << dest << protocolNumber);
  //NS_ASSERT_MSG(protocolNumber==2048,"Only supported protocol is ipv4");

  Ipv4Header ipHeader;
  Ipv4Address dstAddress;
  packet->PeekHeader(ipHeader);
  dstAddress=ipHeader.GetDestination();

  const Ptr<Ngpon2ConnectionSender>& conn = m_oltConnManager->FindDsConnByAddress(dstAddress);
  if(conn == 0) return false;
  else
  {
    return conn->ReceiveUpperLayerSdu(packet);
  }
}

bool 
Ngpon2OltNetDevice::DoSendFrom (const Ptr<Packet>& packet, const Address& source, const Address& dest, uint16_t protocolNumber)
{
  bool sendRst;
  sendRst = Send (packet, dest, protocolNumber);
  return sendRst;
}




void 
Ngpon2OltNetDevice::DoInitialize (void)
{
  NS_LOG_FUNCTION(this);

  Simulator::ScheduleNow(&Ngpon2OltNetDevice::SendDownstreamFrameToChannelPeriodically, this );
  return;
}

void 
Ngpon2OltNetDevice::SendDownstreamFrameToChannelPeriodically ()
{
  NS_LOG_FUNCTION(this);

  uint8_t numCh = m_wdmChannel.size();
  for(uint8_t chId = 0; chId < numCh; chId++)
  {
    Ptr<Ngpon2DsFrame> dsFrame = Create<Ngpon2DsFrame> ();  //create the downstream frame to be processed by various engines

    //Framing sub-layer
    //Note that framing engine will call XGEM engine (for Service-Adaptation sub-layer) directly to fill the payloads.
    //Although we can call XGEM engine and downstream scheduler here, it might be better to keep Ngpon2OltNetDevice short.
    m_oltFramingEngine.at(chId)->ProduceFsDsFrame(dsFrame->GetFsDsFrame ());

    //phy and phy-adaptation layer
    m_oltPhyAdapter.at(chId)->ProcessFsDsFrameFromUpperLayer(dsFrame);

    //send to the channel
    dsFrame->SetChannelId(chId);
    m_oltDbaMonitor->MonitorBwMap(dsFrame);
    m_wdmChannel.at(chId)->SendDownstream (dsFrame);

    m_phyTxEndTrace(dsFrame, Simulator::Now());

    if(m_oltTrafficMonitor->GetMonitorFlag()) m_oltTrafficMonitor->MonitorDlTxChannel(chId, dsFrame->GetSerializedSize ());
  }

    //schedule for the next downstream frame
    Simulator::Schedule (NanoSeconds(m_commonPhy->GetDsFrameSlotSize()), &Ngpon2OltNetDevice::SendDownstreamFrameToChannelPeriodically, this); 

    //tracesource callback for network device statistics
    m_stat.m_currentTime = Simulator::Now().GetNanoSeconds();
    m_deviceStatisticsTrace (m_stat);
}




}// namespace ns3
