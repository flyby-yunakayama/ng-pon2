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

#include "ngpon2-olt-dwa-engine.h"
#include "ngpon2-olt-net-device.h"
#include "ngpon2-channel.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltDwaEngine");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltDwaEngine);

TypeId 
Ngpon2OltDwaEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltDwaEngine")
    .SetParent<Ngpon2OltEngine> ()
    .AddAttribute ("TuningInterval",
                   "Interval between tuning decision.",
                   UintegerValue (125000), // nanosecond
                   MakeUintegerAccessor (&Ngpon2OltDwaEngine::m_tuningInterval),
                   MakeUintegerChecker<uint32_t> ())
  ;
  return tid;
}
TypeId
Ngpon2OltDwaEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltDwaEngine::Ngpon2OltDwaEngine ()
{
  m_enabledChannel.clear();
  m_srcChannelId.clear();
  m_targetChannelId.clear();
  m_onuState.clear();
  m_allocIdTcont.clear();
  m_idOnuAlloc.clear();
}
Ngpon2OltDwaEngine::~Ngpon2OltDwaEngine ()
{
}

void 
Ngpon2OltDwaEngine::AddTcontToDwaEngine (const Ptr<Ngpon2TcontOlt>& tcont)
{
  //m_usAllTconts.push_back(tcont);
  uint16_t onuId = tcont->GetOnuId ();
  uint16_t allocId = tcont->GetAllocId ();
  m_allocIdTcont.insert(std::make_pair(allocId, tcont));
  m_idOnuAlloc.insert(std::make_pair(onuId, allocId));
  return;
}

void 
Ngpon2OltDwaEngine::SetInitialOnuState (uint16_t onuId, uint8_t chId)
{
  std::vector<E_oltState> state;
  state.clear();
  for(uint8_t ch = 0; ch < m_numChannel; ch++)
  {
    if(ch == chId) {
      state.push_back(E_hosting);
    } else {
      state.push_back(E_unaware);
    }
  }
  m_onuState.insert(make_pair(onuId, state));
  m_srcChannelId.insert( std::pair<uint16_t, uint8_t>(onuId, chId) );
  m_targetChannelId.insert( std::pair<uint16_t, uint8_t>(onuId, chId) );
  
  const Ptr<Ngpon2OltDwaMonitor>& dwaMonitor = m_device->GetDwaMonitor ( );
  dwaMonitor->MonitorOnuState (m_numChannel, onuId, m_onuState[onuId]);
  dwaMonitor->AddOnu (onuId);
  dwaMonitor->MonitorOnuPerChannel (m_numChannel);
  
  return;
}

void 
Ngpon2OltDwaEngine::JudgeTuningPeriodically ()
{
  if(CheckTuningRequired () == true) GetReadyToTune ();
  Simulator::Schedule (NanoSeconds(m_tuningInterval), &Ngpon2OltDwaEngine::JudgeTuningPeriodically, this);
}

void 
Ngpon2OltDwaEngine::GetReadyToTune ()
{
  uint16_t onuId = GetOnuToTune ();
  const Ptr<Ngpon2Channel>& targetChannel = GetTargetChannel ();
  StartTuningProcess (onuId, targetChannel);
}

void 
Ngpon2OltDwaEngine::StartTuningProcess (uint16_t onuId, const Ptr<Ngpon2Channel>& targetChannel)
{
  const Ptr<Ngpon2OltDwaMonitor>& dwaMonitor = m_device->GetDwaMonitor ( );
  dwaMonitor->MonitorOnuPerChannel (m_numChannel);
  
  const Ptr<Ngpon2Channel>& srcChannel = m_enabledChannel[onuId];
  m_srcChannelId[onuId] = srcChannel->GetChannelId ();
  m_targetChannelId[onuId] = targetChannel->GetChannelId ();
  SetOnuState (onuId, m_srcChannelId[onuId], E_redirecting);
  SetOnuState (onuId, m_targetChannelId[onuId], E_expecting);
  
  SendTuningControl (onuId, 0x00); // 0x00:Request
  return;
}

void 
Ngpon2OltDwaEngine::TransitToSeeingOff (uint16_t onuId)
{
  SetOnuState (onuId, m_srcChannelId[onuId], E_seeingOff);
  
  const Ptr<Ngpon2Channel>& targetChannel = m_device->GetChannel (m_targetChannelId[onuId]);
  SetEnabledChannel (onuId, targetChannel);
  
  return;
}

void 
Ngpon2OltDwaEngine::FinishTuning (uint16_t onuId)
{
  SetOnuState (onuId, m_srcChannelId[onuId], E_unaware);
  SetOnuState (onuId, m_targetChannelId[onuId], E_hosting);
  
  m_srcChannelId[onuId] = m_targetChannelId[onuId];
  SendTuningControl (onuId, 0x01); // 0x01:Complete_d
  
  const Ptr<Ngpon2OltDwaMonitor>& dwaMonitor = m_device->GetDwaMonitor ( );
  dwaMonitor->MonitorOnuPerChannel (m_numChannel);
  return;
}

void 
Ngpon2OltDwaEngine::SendTuningControl (uint16_t onuId, uint8_t operationCode) // 0x00:Request, 0x01:Complete_d
{
  const Ptr<Ngpon2OltPloamEngine>& srcPloamEngine = m_device->GetPloamEngine (m_srcChannelId[onuId]);
  const Ptr<Ngpon2OltPhyAdapter>& targetPhyAdapter = m_device->GetPhyAdapter(m_targetChannelId[onuId]);
  
  uint16_t scheduledSfc;
  if(operationCode == 0x00)
  {
    scheduledSfc = CalculateScheduledSfc (onuId);
  }
  else if(operationCode == 0x01)
  {
    scheduledSfc = 0x0000;
  }
  
  uint8_t  rollbackFlag = 0x00;
  uint32_t targetDsPonId = targetPhyAdapter->GetPonid () & 0xffffffff;
  uint32_t targetUsPonId = targetDsPonId;
  uint8_t  calibrationFlag = 0x00;
  
  uint8_t content[36];
  content[0] = operationCode; // 0x00:Request, 0x01:Complete_d
  content[1] = scheduledSfc >> 8; // The 16 least significant bits of SFC
  content[2] = scheduledSfc & 0xff;
  content[3] = rollbackFlag; // 0x01: rollback available, 0x00: no rollback
  content[4] = (targetDsPonId >> 24) & 0xff;
  content[5] = (targetDsPonId >> 16) & 0xff;
  content[6] = (targetDsPonId >> 8) & 0xff;
  content[7] = targetDsPonId & 0xff;
  content[8] = (targetUsPonId >> 24) & 0xff;
  content[9] = (targetUsPonId >> 16) & 0xff;
  content[10] = (targetUsPonId >> 8) & 0xff;
  content[11] = targetUsPonId & 0xff;
  content[12] = calibrationFlag; // 0x00: no calibration information
  
  srcPloamEngine->GeneratePloamMessage (true, onuId, 0x15, content); // 0x15: Tuning_control
  
  return;
}

void 
Ngpon2OltDwaEngine::SetOnuState (uint16_t onuId, uint8_t channelId, E_oltState state)
{
  m_onuState[onuId][channelId] = state;
  
  const Ptr<Ngpon2OltDwaMonitor>& dwaMonitor = m_device->GetDwaMonitor ( );
  dwaMonitor->MonitorOnuState (m_numChannel, onuId, m_onuState[onuId]);
}




}//namespace ns3
