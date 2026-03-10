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

#include "ngpon2-olt-conn-manager.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltConnManager");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltConnManager);

TypeId 
Ngpon2OltConnManager::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltConnManager")
    .SetParent<Ngpon2OltEngine> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltConnManager::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}




Ngpon2OltConnManager::Ngpon2OltConnManager (): m_dsConnsPortIndex(65536,(Ptr<Ngpon2ConnectionSender>)0),
  m_broadcastConns(0), m_onus(1024,(Ptr<Ngpon2OltConnPerOnu>)0), m_tconts(16384,(Ptr<Ngpon2TcontOlt>)0)
{
}
Ngpon2OltConnManager::~Ngpon2OltConnManager ()
{
}




void 
Ngpon2OltConnManager::AddOneOnu4Conns (const Ptr<Ngpon2OltConnPerOnu>& onu4Conns)
{
  NS_LOG_FUNCTION(this);

  int i = onu4Conns->GetOnuId ();
  NS_ASSERT_MSG((i<1023), "ONU-ID is too large (unlawful)!!!");

  m_onus[i] = onu4Conns;
}
const Ptr<Ngpon2OltConnPerOnu>& 
Ngpon2OltConnManager::GetOneOnu4ConnsById (uint16_t onuId) const 
{
  NS_LOG_FUNCTION(this);
  NS_ASSERT_MSG((onuId<1023), "Onu-ID is too large (unlawful)!!!");

  return m_onus[onuId];
}

void 
Ngpon2OltConnManager::AddOneUsTcont (const Ptr<Ngpon2TcontOlt>& tcont, uint16_t onuId)
{
  NS_LOG_FUNCTION(this);

  NS_ASSERT_MSG((onuId<1023), "ONU-ID is too large (unlawful)!!!");

  const Ptr<Ngpon2OltConnPerOnu>& onu  = GetOneOnu4ConnsById (onuId);
  if(onu != 0)
  {
    NS_ASSERT_MSG((tcont->GetAllocId()<16384), "Alloc-ID is too large (unlawful)!!!");

    onu->AddOneUsTcont(tcont);
    m_tconts[tcont->GetAllocId()] = tcont;
  }
}

void 
Ngpon2OltConnManager::AddOneUsConn (const Ptr<Ngpon2ConnectionReceiver>& conn, uint16_t allocId)
{
  NS_LOG_FUNCTION(this);
  NS_ASSERT_MSG((allocId<16384), "Alloc-ID is too large (unlawful)!!!");

  const Ptr<Ngpon2TcontOlt>& tcont = GetTcontById (allocId);
  if(tcont != 0) tcont->AddOneConnection(conn);
}




uint32_t
Ngpon2OltConnManager::GetNumberOfOnus ()
{
  NS_LOG_FUNCTION(this);

  uint32_t numOnus=0;
  
  for(uint32_t i=0;i<m_onus.size();i++)
    if(m_onus[i]!=0)
      numOnus++;

  return numOnus;
}

uint32_t
Ngpon2OltConnManager::GetNumberOfTconts ()
{
  NS_LOG_FUNCTION(this);

  uint32_t numTconts=0;

  for(uint32_t i=0; i<m_onus.size(); i++)
  {
    if(m_onus[i]!=0) numTconts += m_onus[i]->GetNumberOfTconts();
  }

  return numTconts;
}




}; // namespace ns3

