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

#include "ngpon2-link-info.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2LinkInfo");

namespace ns3 {
NS_OBJECT_ENSURE_REGISTERED (Ngpon2LinkInfo);

TypeId 
Ngpon2LinkInfo::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2LinkInfo")
    .SetParent<Object> ()
    .AddConstructor<Ngpon2LinkInfo> ()
  ;
  return tid;
}
TypeId 
Ngpon2LinkInfo::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2LinkInfo::Ngpon2LinkInfo ():
  m_onuId(0),
  m_activeDsKeys(MAX_NUMBER_OF_KEYS),
  m_curDsKeyIndex(0),
  m_activeUsKeys(MAX_NUMBER_OF_KEYS),
  m_curUsKeyIndex(0),
  m_profiles(MAX_NUMBER_OF_PROFILES),
  m_curProfileIndex(0),
  m_eqDelay(0),
  m_ploamMsgQueue(),
  m_dyingGasp(false),
  m_ploamExistAtOnu(false)
{
}
Ngpon2LinkInfo::~Ngpon2LinkInfo ()
{
}




void 
Ngpon2LinkInfo::AddPloam2TxQueue (const Ptr<Ngpon2FsPloam>& msg)
{
  m_ploamMsgQueue.push(msg);
}

const Ptr<Ngpon2FsPloam> 
Ngpon2LinkInfo::GetPloam2Transmit(void)
{
  Ptr<Ngpon2FsPloam> msg = m_ploamMsgQueue.front( );

  m_ploamMsgQueue.pop( );

  return msg;
}

bool 
Ngpon2LinkInfo::HasPloam2Transmit4ONU(void) const
{
  int num = m_ploamMsgQueue.size();

  if(num<=0) return false;
  else return true;
}




void Ngpon2LinkInfo::DeepCopy(const Ptr<Ngpon2LinkInfo>& linkInfo)
{
  m_onuId = linkInfo->m_onuId;

  m_curDsKeyIndex = linkInfo->m_curDsKeyIndex;
  int num = linkInfo->m_activeDsKeys.size();
  for(int i=0; i<num; i++)
  {
    if(linkInfo->m_activeDsKeys[i] !=0)
    {
      Ptr<Ngpon2Key> key = CreateObject<Ngpon2Key> ();
      key->DeepCopy(linkInfo->m_activeDsKeys[i]);
      m_activeDsKeys[i] = key;
    }
  }

  m_curUsKeyIndex = linkInfo->m_curUsKeyIndex;
  num = linkInfo->m_activeUsKeys.size();
  for(int i=0; i<num; i++)
  {
    if(linkInfo->m_activeUsKeys[i] !=0)
    {
      Ptr<Ngpon2Key> key = CreateObject<Ngpon2Key> ();
      key->DeepCopy(linkInfo->m_activeUsKeys[i]);
      m_activeUsKeys[i] = key;
    }
  }

  m_curProfileIndex = linkInfo->m_curProfileIndex;
  num = linkInfo->m_profiles.size();
  for(int i=0; i<num; i++)
  {
    if(linkInfo->m_profiles[i] !=0)
    {
      Ptr<Ngpon2BurstProfile> profile = CreateObject<Ngpon2BurstProfile> ();
      profile->DeepCopy(linkInfo->m_profiles[i]);
      m_profiles[i] = profile;
    }
  }

  m_eqDelay = linkInfo->m_eqDelay;

  m_dyingGasp = linkInfo->m_dyingGasp;

  m_ploamExistAtOnu = linkInfo->m_ploamExistAtOnu;
}




}; // namespace ns3
