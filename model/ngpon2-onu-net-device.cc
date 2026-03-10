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

#include "ns3/log.h"
#include "ns3/address.h"
#include "ns3/ipv4-header.h"
#include "ns3/traced-callback.h"

#include "ngpon2-onu-net-device.h"
#include "pon-channel.h"

#include "ngpon2-ds-frame.h"
#include "ngpon2-fs-ds-frame.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuNetDevice");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuNetDevice);

TypeId 
Ngpon2OnuNetDevice::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuNetDevice")
    .SetParent<Ngpon2NetDevice> ()
    .AddConstructor<Ngpon2OnuNetDevice> ()
    .AddTraceSource ("PhyTxEnd",
        "Trace source indicating a packet has been completely transmited by the device",
        MakeTraceSourceAccessor (&Ngpon2OnuNetDevice::m_phyTxEndTrace))
    .AddTraceSource ("PhyRxEnd",
        "Trace source indicating a packet has been completely received by the device",
        MakeTraceSourceAccessor (&Ngpon2OnuNetDevice::m_phyRxEndTrace))
  ;
  return tid;
}
TypeId
Ngpon2OnuNetDevice::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuNetDevice::Ngpon2OnuNetDevice () : Ngpon2NetDevice ()
{	
}
Ngpon2OnuNetDevice::~Ngpon2OnuNetDevice ()
{
}




void 
Ngpon2OnuNetDevice::ReceivePonFrameFromChannel (const Ptr<PonFrame>& frame)
{
  NS_LOG_FUNCTION (this);

  const Ptr<Ngpon2DsFrame>& dsFrame = DynamicCast<Ngpon2DsFrame, PonFrame>(frame);

  //Get the enabled channel
  const Ptr<Ngpon2Channel>& enabledChannel = m_onuDwaEngine->GetEnabledChannel();
  uint8_t enabledChannelId = enabledChannel->GetChannelId();
  Ngpon2OnuDwaEngine::E_onuState state = m_onuDwaEngine->GetState ();

  //PMD layer and PHY Adaptation sub-layer;
  uint8_t chId = dsFrame->GetChannelId();
  if(chId == enabledChannelId)
  {
    if(state != Ngpon2OnuDwaEngine::E_offSync && state != Ngpon2OnuDwaEngine::E_profileLearning)
    {
      m_onuPhyAdapter.at(chId)->ProcessNgpon2DsFrameFromChannel (dsFrame);

      //Framing sublayer; It will call XGEM engine to process the XGEM frames.
      m_onuFramingEngine->ParseFsDownstreamFrame(dsFrame->GetFsDsFrame ());

      //tracesource callback for network device statistics
      m_stat.m_currentTime = Simulator::Now().GetNanoSeconds();
      m_deviceStatisticsTrace (m_stat);
    }
  }

  return;
}

bool 
Ngpon2OnuNetDevice::DoSend (const Ptr<Packet>& packet, const Address& dest, uint16_t protocolNumber)
{
  NS_LOG_FUNCTION (this<<packet << dest << protocolNumber);

  Ipv4Header ipHeader;
  packet->PeekHeader(ipHeader);
  Ipv4Address srcAddress=ipHeader.GetSource();

  const Ptr<Ngpon2ConnectionSender>& conn = m_onuConnManager->FindUsConnByAddress(srcAddress);
  if(conn==0) return false;
  else 
  {
    if(m_onuTrafficMonitor->GetMonitorFlag()) m_onuTrafficMonitor->MonitorUlRx (conn->GetAllocId (), packet->GetSize ());
    return conn->ReceiveUpperLayerSdu(packet);
  }
}

bool 
Ngpon2OnuNetDevice::DoSendFrom (const Ptr<Packet>& packet, const Address& source, const Address& dest, uint16_t protocolNumber)
{
  return Send(packet, dest, protocolNumber);
}

void 
Ngpon2OnuNetDevice::ProduceAndTransmitUsBurst (const Ptr<Ngpon2FsBwmap>& map, uint16_t first)
{
  NS_LOG_FUNCTION (this);

  //create the upstream burst to be processed by various engines
  Ptr<Ngpon2UsBurst> usBurst = Create<Ngpon2UsBurst> ();

  ////////////////////produce the upstream burst with various engines;
  /** Framing sub-layer
   *  Framing engine will call XGEM engine (for Service-Adaptation sub-layer) and DBA engine directly to fill the payloads.
   *  Although we can call Framing, XGEM engine, and upstream scheduler here, it might better to keep Ngpon2OnuNetDevice short.
   */
  m_onuFramingEngine->ProduceFsUsBurst(usBurst->GetFsUsBurst(), map, first);

  //Get the burst profile that should be used by this burst
  const Ptr<Ngpon2FsBwAllocation>& bwAlloc = map->GetBwAllocationByIndex (first);
  NS_ASSERT_MSG((bwAlloc!=0), "Cannot find the Ngpon2FsBwAllocation used to produce this burst!!!");
  const Ptr<Ngpon2BurstProfile>& profile = (m_onuPloamEngine->GetLinkInfo ())->GetProfileByIndex (bwAlloc->GetBurstProfileIndex());

  //Get the enabled channel
  const Ptr<Ngpon2Channel>& enabledChannel = m_onuDwaEngine->GetEnabledChannel();
  uint8_t chId = enabledChannel->GetChannelId();
  usBurst->SetChannelId(chId);
  
  //PHY and PHY_Adapdation sub-layer
  m_onuPhyAdapter.at(chId)->ProcessFsBurstFromUpperLayer(usBurst, profile);

  //send the burst out
  if(m_onuTrafficMonitor->GetMonitorFlag()) m_onuTrafficMonitor->MonitorUlTx(chId, usBurst->GetSerializedSize ());
  m_wdmChannel.at(chId)->SendUpstream (usBurst, m_wdmChannelIndex.at(chId));

  //m_phyTxEndTrace(usBurst, Simulator::Now());
}




}//namespace ns3
