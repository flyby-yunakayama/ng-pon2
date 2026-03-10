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

#include "ngpon2-olt-ploam-engine.h"
#include "ngpon2-olt-dwa-engine.h"
#include "ngpon2-olt-net-device.h"
#include "ngpon2-channel.h"   //the constant for maximal onus per ngpon2




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltPloamEngine");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltPloamEngine);

TypeId 
Ngpon2OltPloamEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltPloamEngine")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltPloamEngine> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltPloamEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}




Ngpon2OltPloamEngine::Ngpon2OltPloamEngine ():
  m_ucSeqNo(1), m_bcSeqNo(1), 
  m_linkInfos(Ngpon2Channel::MAXIMAL_NODES_PER_NGPON2),
  m_ploamMsgsToBroadcast(0), m_ploamMsgsToUnicast(0)
{
}
Ngpon2OltPloamEngine::~Ngpon2OltPloamEngine ()
{
}

void 
Ngpon2OltPloamEngine::ReceivePloamMessage (const Ptr<Ngpon2FsPloam>& msg, uint16_t onuId)
{
  NS_LOG_FUNCTION(this);

  uint8_t type = msg->GetType ();
  //uint8_t seqNo = msg->GetSeqNo (); // needed for Acknowledge
  
  if(type == 0x1A) // Tuning_Response
  {
    ProcessPloamTuningResponse (msg, onuId);
  }

  return;
}

void 
Ngpon2OltPloamEngine::ProcessPloamTuningResponse (const Ptr<Ngpon2FsPloam>& msg, uint16_t onuId)
{
  uint8_t content[36];
  msg->GetContent (content);
  
  uint8_t operationCode = content[0]; // 0x00:ACK, 0x01:NACK, 0x03:Complete_u, 0x04:ROLLBACK
  uint8_t responseCode = content[1]; // 0x00:ACK or Complete_u, 0x01,02,04,08,10,20,40:NACK, 0x81,82,84:ROLLBACK
  // uint32_t vendorId = content[2] << 24 | content[3] << 16 | content[4] << 8 | content[5];
  // uint32_t vssn = content[6] << 24 | content[7] << 16 | content[8] << 8 | content[9];
  // uint16_t correlationTag = content[10] << 8 | content[11];
  // uint32_t ponId = content[12] << 24 | content[13] << 16 | content[14] << 8 | content[15]; // ponId received by ONU in its current DS wavelength channel
  // uint8_t uwlchId = content[16]; // 0000UUUU, where UUUU - the UWLCH ID of the US wavelength channel in which ONU is transmitting
  // uint64_t calibrationRecordStatus = content[17] << 56 << content[18] << 48 << content[19] << 40 << content[20] << 32 << content[21] << 24 | content[22] << 16 | content[23] << 8 | content[24];
  // uint8_t tuningGranularity = content[25];
  // uint8_t oneStepTuningTime = content[26];
  // uint8_t usLineRateCapability = content[29]; // 000000HL, H: 10G support (1/0), L: 2.5G support (1/0)
  // uint8_t attenuation = content[30];
  // padding : content[31]--[35]
  
  const Ptr<Ngpon2OltDwaEngine>& dwaEngine = m_device->GetDwaEngine ();
  if(operationCode == 0x00 && responseCode == 0x00) // ACK
  {
    dwaEngine->TransitToSeeingOff (onuId);
  }
  else if(operationCode == 0x03 && responseCode == 0x00) // Complete_u
  {
    dwaEngine->FinishTuning (onuId);
  }
  
  return;
}

void
Ngpon2OltPloamEngine::GeneratePloamMessage (bool unicast, uint16_t onuId, uint8_t mtype, uint8_t *content)
{
  NS_LOG_FUNCTION(this);

  Ptr<Ngpon2FsPloam> ploam = Create<Ngpon2FsPloam>();
  
  if(unicast == true)
  {
    ploam->SetOnuId (onuId);
    ploam->SetType (mtype);
    ploam->SetSeqNo (m_ucSeqNo);
    ploam->SetContent (content);
    m_ucSeqNo += 1;
    
    m_ploamMsgsToUnicast.push_back(ploam);
  }
  else
  {
    ploam->SetOnuId (-1);
    ploam->SetType (mtype);
    ploam->SetSeqNo (m_bcSeqNo);
    ploam->SetContent (content);
    m_bcSeqNo += 1;
    
    m_ploamMsgsToBroadcast.push_back(ploam);
  }

  return;
}

std::list< Ptr<Ngpon2FsPloam> >& 
Ngpon2OltPloamEngine::GetPloamsForTransmit(void)
{
  NS_LOG_FUNCTION(this);

  m_ploamMsgsToUnicastInCurrentFrame.clear();
  while(m_ploamMsgsToUnicast.size() > 0) // maximum number of PLOAM message ?
  {
    m_ploamMsgsToUnicastInCurrentFrame.push_back(m_ploamMsgsToUnicast.front());
    m_ploamMsgsToUnicast.pop_front();
  }
  return m_ploamMsgsToUnicastInCurrentFrame;
}




}; // namespace ns3

