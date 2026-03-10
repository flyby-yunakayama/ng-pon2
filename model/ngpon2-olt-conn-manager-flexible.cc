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

#include "ngpon2-olt-conn-manager-flexible.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltConnManagerFlexible");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltConnManagerFlexible);

TypeId 
Ngpon2OltConnManagerFlexible::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltConnManagerFlexible")
    .SetParent<Ngpon2OltConnManager> ()
    .AddConstructor<Ngpon2OltConnManagerFlexible> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltConnManagerFlexible::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltConnManagerFlexible::Ngpon2OltConnManagerFlexible ():Ngpon2OltConnManager(), m_dsConnsAddressIndex()
{
}
Ngpon2OltConnManagerFlexible::~Ngpon2OltConnManagerFlexible ()
{
}




void 
Ngpon2OltConnManagerFlexible::AddOneDsConn (const Ptr<Ngpon2ConnectionSender>& conn, bool isBroadcast, uint16_t onuId)
{
  NS_LOG_FUNCTION(this);
  NS_ASSERT_MSG((onuId<1023), "ONU-ID is too large (unlawful)!!!");

  if(isBroadcast)
  {
    AddOneBroadcastDsConnection(conn);
    m_dsConnsPortIndex[conn->GetXgemPort()] = conn;
    m_dsConnsAddressIndex.insert ( std::pair<Address, Ptr<Ngpon2ConnectionSender> >(conn->GetUpperLayerAddr(),conn) );
  }
  else
  {
    Ptr<Ngpon2OltConnPerOnu> onu  = GetOneOnu4ConnsById (onuId);
    if(onu != 0) 
    { 
      onu->AddOneDsConn(conn); 
      m_dsConnsPortIndex[conn->GetXgemPort()] = conn;
      m_dsConnsAddressIndex.insert ( std::pair<Address, Ptr<Ngpon2ConnectionSender> >(conn->GetUpperLayerAddr(),conn) );
    }
  }
  
}

const Ptr<Ngpon2ConnectionSender>& 
Ngpon2OltConnManagerFlexible::FindDsConnByAddress (const Address& addr)
{
  return m_dsConnsAddressIndex[addr];
}

const Ptr<Ngpon2ConnectionSender>& 
Ngpon2OltConnManagerFlexible::FindBroadcastConnByAddress (const Address& addr)
{
  return m_dsConnsAddressIndex[addr];
}




}; // namespace ns3
