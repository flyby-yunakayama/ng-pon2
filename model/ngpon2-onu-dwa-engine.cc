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
#include "ns3/simulator.h"
#include "ns3/uinteger.h"

#include "ngpon2-onu-dwa-engine.h"
#include "ngpon2-onu-net-device.h"
#include "ngpon2-channel.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuDwaEngine");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuDwaEngine);

TypeId 
Ngpon2OnuDwaEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuDwaEngine")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuDwaEngine> ()
    .AddAttribute ("TimeOffSync",
                   "The time for DS tuning: Off-Sync [ns].",
                   UintegerValue (5000000), // ns
                   MakeUintegerAccessor (&Ngpon2OnuDwaEngine::m_timeOffSync),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("TimeProfileLearning",
                   "The time for DS tuning: ProfileLearning [ns].",
                   UintegerValue (5000000), // ns
                   MakeUintegerAccessor (&Ngpon2OnuDwaEngine::m_timeProfileLearning),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("TimeUsTuning",
                   "The time for US tuning [ns].",
                   UintegerValue (5000000), // ns
                   MakeUintegerAccessor (&Ngpon2OnuDwaEngine::m_timeUsTuning),
                   MakeUintegerChecker<uint32_t> ())
  ;
  return tid;
}
TypeId
Ngpon2OnuDwaEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuDwaEngine::Ngpon2OnuDwaEngine () : m_numChannel(0), m_enabledChannel(0), m_state(E_associated) 
{
}
Ngpon2OnuDwaEngine::~Ngpon2OnuDwaEngine ()
{
}

void 
Ngpon2OnuDwaEngine::SetScheduledSfc (uint16_t scheduledSfc, uint32_t targetDsPonId, uint32_t targetUsPonId)
{
  SendTuningResponse (0x00); // 0x00: ACK
  m_scheduledSfc = scheduledSfc;
  m_targetDsPonId = targetDsPonId;
  m_targetUsPonId = targetUsPonId;
  SetState (E_pending);
  
  const Ptr<Ngpon2OnuDwaMonitor>& dwaMonitor = m_device->GetDwaMonitor ( );
  dwaMonitor->SetScheduledSfc ();
  return;
}

void 
Ngpon2OnuDwaEngine::StartTuning (uint32_t ponId)
{
  
  if(ponId != GetTargetDsPonId ()) // Rx only or Rx & Tx tuning -> O8 (DS Tuning State: Off-Sync)
  {
    TransitToOffSync ();
  }
  else if(ponId != GetTargetUsPonId ()) // Tx only tuning -> O9 (US Tuning State)
  {
    TransitToUsTuning ();
  }
  else // No tuning
  {
    //
  }
  return;
}

void 
Ngpon2OnuDwaEngine::TransitToOffSync ()
{
  SetState(E_offSync);
  Simulator::Schedule (NanoSeconds(m_timeOffSync), &Ngpon2OnuDwaEngine::TransitToProfileLearning, this);
  return;
}

void 
Ngpon2OnuDwaEngine::TransitToProfileLearning ()
{
  SetState(E_profileLearning);
  Simulator::Schedule (NanoSeconds(m_timeProfileLearning), &Ngpon2OnuDwaEngine::TransitToUsTuning, this);
  return;
}

void 
Ngpon2OnuDwaEngine::TransitToUsTuning ()
{
  for(uint8_t ch = 0; ch < m_numChannel; ch++) {
    const Ptr<Ngpon2OnuPhyAdapter>& phyAdapter = m_device->GetPhyAdapter (ch);
    if(m_targetDsPonId == phyAdapter->GetPonid ( )) {
      const Ptr<Ngpon2Channel>& channel = m_device->GetChannel (ch);
      SetEnabledChannel (channel);
    }
  }
  
  SetState(E_usTuning);
  
  Simulator::Schedule (NanoSeconds(m_timeUsTuning), &Ngpon2OnuDwaEngine::SendTuningResponse, this, 0x03); // 0x03: Complete_u
  return;
}

void 
Ngpon2OnuDwaEngine::FinishTuning ()
{
  SetState(E_associated);
  return;
}

void 
Ngpon2OnuDwaEngine::SendTuningResponse (uint8_t operationCode) // 0x00: ACK, 0x03: Complete_u
{
  const Ptr<Ngpon2Channel>& enabledChannel = GetEnabledChannel ();
  const Ptr<Ngpon2OnuPloamEngine>& ploamEngine = m_device->GetPloamEngine ();
  const Ptr<Ngpon2OnuPhyAdapter>& phyAdapter = m_device->GetPhyAdapter (enabledChannel->GetChannelId ());
  
  uint8_t  responseCode = 0x00; // 0x00: ACK, Complete_u
  uint32_t vendorId = 0x00000000;
  uint32_t vssn = 0x00000000;
  uint16_t correlationTag = 0x0000;
  uint32_t ponId = phyAdapter->GetPonid () & 0xffffffff;
  uint8_t  uwlchId = enabledChannel->GetChannelId ();
  uint64_t calibrationRecordStatus = 0x0000000000000000;
  uint8_t  tuningGranularity = 0x00;
  uint8_t  oneStepTuningTime = 0x00;
  uint8_t  usLineRateCapability = 0x03; // 000000HI, H=1: US 10G supported, L=1 US 2.5G supported
  uint8_t  attenuation = 0x00;
  
  uint8_t content[36];
  content[0] = operationCode; // 0x00:ACK, 0x03:Complete_u
  content[1] = responseCode; // 0x00: ACK, Complete_u
  content[2] = (vendorId >> 24) & 0xff;
  content[3] = (vendorId >> 16) & 0xff;
  content[4] = (vendorId >> 8) & 0xff;
  content[5] = vendorId & 0xff;
  content[6] = (vssn >> 24) & 0xff;
  content[7] = (vssn >> 16) & 0xff;
  content[8] = (vssn >> 8) & 0xff;
  content[9] = vssn & 0xff;
  content[10] = (correlationTag >> 8) & 0xff;
  content[11] = correlationTag & 0xff;
  content[12] = (ponId >> 24) & 0xff;
  content[13] = (ponId >> 16) & 0xff;
  content[14] = (ponId >> 8) & 0xff;
  content[15] = ponId & 0xff;
  content[16] = uwlchId;
  content[17] = (calibrationRecordStatus >> 56) & 0xff;
  content[18] = (calibrationRecordStatus >> 48) & 0xff;
  content[19] = (calibrationRecordStatus >> 40) & 0xff;
  content[20] = (calibrationRecordStatus >> 32) & 0xff;
  content[21] = (calibrationRecordStatus >> 24) & 0xff;
  content[22] = (calibrationRecordStatus >> 16) & 0xff;
  content[23] = (calibrationRecordStatus >> 8) & 0xff;
  content[24] = calibrationRecordStatus & 0xff;
  content[25] = tuningGranularity;
  content[26] = oneStepTuningTime;
  content[29] = usLineRateCapability;
  content[30] = attenuation;
  
  ploamEngine->GeneratePloamMessage (0x1A, content); // 0x1A: Tuning_response
  
  return;
}

void 
Ngpon2OnuDwaEngine::SetState (E_onuState state)
{
  m_state = state;
  
  const Ptr<Ngpon2OnuDwaMonitor>& dwaMonitor = m_device->GetDwaMonitor ( );
  dwaMonitor->MonitorState (state);
}




}//namespace ns3
