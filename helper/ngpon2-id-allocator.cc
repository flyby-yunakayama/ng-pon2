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

#include "ngpon2-id-allocator.h"

namespace ns3 {

Ngpon2IdAllocator::Ngpon2IdAllocator(uint8_t onuNetmaskLen)
{
  m_nextOnuId = 0;
  m_onuNetmaskLen = onuNetmaskLen;
}

Ngpon2IdAllocator::~Ngpon2IdAllocator()
{
}

uint16_t 
Ngpon2IdAllocator::GetOneNewOnuId (void)
{
  NS_ASSERT_MSG((m_nextOnuId<1023), "Too many ONUs are added to the network (>1024).");
  //1023 is used when broadcasting ploam in downstream

  return m_nextOnuId++;
}

}//namespace ns3
