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
#include "ns3/assert.h"

#include "ns3/ipv4-address.h"

#include "ngpon2-id-allocator-speed.h"

namespace ns3 {

Ngpon2IdAllocatorSpeed::Ngpon2IdAllocatorSpeed(uint8_t onuNetmaskLen) : Ngpon2IdAllocator(onuNetmaskLen), m_nextAllocIds(1024)
{
  for(int i=0; i < 1024; i++) m_nextAllocIds[i] = 1;  //to jump alloc-id for omci.
  m_nextBroadcastPortIndex = 1;
}

Ngpon2IdAllocatorSpeed::~Ngpon2IdAllocatorSpeed()
{
}

uint16_t 
Ngpon2IdAllocatorSpeed::GetOneNewAllocId (uint16_t onuId)
{
  NS_ASSERT_MSG((onuId<1023), "ONU-ID is too large!!!");

  uint16_t next2Assign = m_nextAllocIds[onuId];
  NS_ASSERT_MSG((next2Assign<16), "Too many Alloc-IDs are added to the network.");

  m_nextAllocIds[onuId] = m_nextAllocIds[onuId] + 1;
  return (next2Assign * 1024 + onuId);
}

uint16_t 
Ngpon2IdAllocatorSpeed::GetOneNewUpstreamPortId (uint16_t onuId, const Address& addr)
{
  NS_ASSERT_MSG((onuId<1023), "ONU-ID is too large!!!");

  Ipv4Address ipv4Addr = Ipv4Address::ConvertFrom (addr);
  uint32_t temp = ipv4Addr.Get();
  uint16_t onuIdInAddr = temp >> ((32 - m_onuNetmaskLen)) % 1024;
  NS_ASSERT_MSG((onuId == onuIdInAddr), "Strange Address!!!!");

  uint16_t index = temp & 0x0000003F;
  return onuId + index*1024;
}

uint16_t 
Ngpon2IdAllocatorSpeed::GetOneNewDownstreamPortId (uint16_t onuId, const Address& addr)
{
  NS_ASSERT_MSG((onuId<1024), "ONU-ID is too large!!!");   //1023 will be used for broadcast connections.
  
  if(onuId == 1023)
  {
    uint16_t tmpIndex = m_nextBroadcastPortIndex;
    uint16_t port = onuId + tmpIndex * 1024;
    m_nextBroadcastPortIndex++;
    return port;
  }
  else
  {
    Ipv4Address ipv4Addr = Ipv4Address::ConvertFrom (addr);
    uint32_t temp = ipv4Addr.Get();
    uint16_t onuIdInAddr = temp >> ((32 - m_onuNetmaskLen)) % 1024;
    NS_ASSERT_MSG((onuId == onuIdInAddr), "Strange Address!!!!");

    uint16_t index = temp & 0x0000003F;
    return onuId + index*1024;
  }
}

uint16_t 
Ngpon2IdAllocatorSpeed::GetOneNewBroadcastDownstreamPortId (const Address& addr)
{
  return GetOneNewDownstreamPortId (1023, addr);
}

}//namespace ns3
