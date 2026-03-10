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

#include "ngpon2-onu-ploam-engine.h"
#include "ngpon2-onu-dwa-engine.h"
#include "ngpon2-onu-net-device.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuPloamEngine");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuPloamEngine);

TypeId 
Ngpon2OnuPloamEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuPloamEngine")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuPloamEngine> ()
  ;
  return tid;
}
TypeId 
Ngpon2OnuPloamEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuPloamEngine::Ngpon2OnuPloamEngine (): m_seqNo(1), m_linkInfo(0)
{
}
Ngpon2OnuPloamEngine::~Ngpon2OnuPloamEngine ()
{
}




void 
Ngpon2OnuPloamEngine::ReceivePloamMessage (const Ptr<Ngpon2FsPloam>& msg)
{
  NS_LOG_FUNCTION(this);
  
  uint8_t type = msg->GetType ();
  //uint8_t seqNo = msg->GetSeqNo ();
  
  if(msg->GetOnuId () == m_device->GetOnuId () || msg->GetOnuId () == -1) // to this ONU or Broadcast
  {
    if(type == 0x15) // Tuning_Control
    {
      Simulator::Schedule (NanoSeconds(750000), &Ngpon2OnuPloamEngine::ProcessPloamTuningControl, this, msg); // 750us for processing. PLOAM queue size is not considered. 
    }
  }
  return;
}

void 
Ngpon2OnuPloamEngine::ProcessPloamTuningControl (const Ptr<Ngpon2FsPloam>& msg)
{
  uint8_t content[36];
  msg->GetContent (content);
  
  uint8_t operationCode = content[0]; // 0x00:Request, 0x01:Complete_d
  uint16_t scheduledSfc = content[1] << 8 | content[2]; // The 16 least significant bits of SFC
  //uint8_t rollbackFlag = content[3]; // 0x01: rollback available, 0x00: no rollback
  uint32_t targetDsPonId = content[4] << 24 | content[5] << 16 | content[6] << 8 | content[7];
  uint32_t targetUsPonId = content[8] << 24 | content[9] << 16 | content[10] << 8 | content[11];
  //uint8_t calibrationFlag = content[12]; // 0x00: no calibration information
  
  const Ptr<Ngpon2OnuDwaEngine>& dwaEngine = m_device->GetDwaEngine ();
  if(operationCode == 0x00) // Request
  {
    dwaEngine->SetScheduledSfc (scheduledSfc, targetDsPonId, targetUsPonId);
  }
  else if(operationCode == 0x01) // Complete_d
  {
    dwaEngine->FinishTuning ();
  }
  
  return;
}

void
Ngpon2OnuPloamEngine::GeneratePloamMessage (uint8_t mtype, uint8_t *content)
{
  NS_LOG_FUNCTION(this);

  Ptr<Ngpon2FsPloam> ploam = Create<Ngpon2FsPloam>();
  
  ploam->SetOnuId (m_device->GetOnuId ());
  ploam->SetType (mtype);
  ploam->SetSeqNo (m_seqNo);
  ploam->SetContent (content);
  
  m_seqNo += 1;
  m_linkInfo->AddPloam2TxQueue (ploam);

  return;
}




}; // namespace ns3

