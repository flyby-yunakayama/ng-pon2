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
//#include <iostream>

#include "ns3/log.h"
#include "ns3/uinteger.h"

#include "ngpon2-phy.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2Phy");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2Phy);

TypeId 
Ngpon2Phy::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2Phy")
    .SetParent<Object> ()
    .AddAttribute ("DsLinkRate", 
                   "The link rate in downstream direction (Unit: Byte per second).",
                   UintegerValue (NGPON21_DS_LINE_RATE),
                   MakeUintegerAccessor (&Ngpon2Phy::m_dsLinkRate),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("DsFrameSlotSize", 
                   "The duration of each downstream frame (Unit: nano-second).",
                   UintegerValue (NGPON21_DS_FRAME_SLOT_SIZE),
                   MakeUintegerAccessor (&Ngpon2Phy::m_dsFrameSlotSize),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("DsPsbSize", 
                   "The size of downstream frame physical synchronization block (Unit: byte).",
                   UintegerValue (NGPON21_DS_PSB_SIZE),
                   MakeUintegerAccessor (&Ngpon2Phy::m_dsPsbSize),
                   MakeUintegerChecker<uint16_t> ())
    .AddAttribute ("UsLinkRate", 
                   "The link rate in upstream direction (Unit: Byte per second).",
                   UintegerValue (NGPON21_US_LINE_RATE),
                   MakeUintegerAccessor (&Ngpon2Phy::m_usLinkRate),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("UsGuardTime", 
                   "The Guard Time between consecutive upstream bursts (Unit: word / 4bytes).",
                   //"The Guard Time between consecutive upstream bursts (Unit: TQ / 16bytes).",
									 // TQ: 2.5Gbps -> 10Gbps, yasunaga
                   UintegerValue (NGPON21_MINIMUM_GUARD_TIME),
                   MakeUintegerAccessor (&Ngpon2Phy::m_usMinimalGuardTime),
                   MakeUintegerChecker<uint16_t> ())
    .AddAttribute ("DsFecBlockSize", 
                   "The size of a FEC block for downstream direction (Unit: byte).",
                   UintegerValue (NGPON21_FEC_BLOCK_SIZE),
                   MakeUintegerAccessor (&Ngpon2Phy::m_dsFecBlockSize),
                   MakeUintegerChecker<uint16_t> ())
    .AddAttribute ("DsFecBlockDataSize", 
                   "The amount of data in a FEC block for downstream direction (Unit: byte).",
                   UintegerValue (NGPON21_DS_FEC_DATA_SIZE),
                   MakeUintegerAccessor (&Ngpon2Phy::m_dsFecBlockDataSize),
                   MakeUintegerChecker<uint16_t> ())
    .AddAttribute ("UsFecBlockSize", 
                   "The size of a FEC block for upstream direction (Unit: byte).",
                   UintegerValue (NGPON21_FEC_BLOCK_SIZE),
                   MakeUintegerAccessor (&Ngpon2Phy::m_usFecBlockSize),
                   MakeUintegerChecker<uint16_t> ())
    .AddAttribute ("UsFecBlockDataSize", 
                   "The amount of data in a FEC block for upstream direction (Unit: byte).",
                   UintegerValue (NGPON21_US_FEC_DATA_SIZE),
                   MakeUintegerAccessor (&Ngpon2Phy::m_usFecBlockDataSize),
                   MakeUintegerChecker<uint16_t> ())
  ;
  return tid;
}

TypeId
Ngpon2Phy::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2Phy::Ngpon2Phy (): m_dsFsFrameSize(0), m_usPhyFrameSize(0)
{
}
Ngpon2Phy::~Ngpon2Phy ()
{
}




uint32_t 
Ngpon2Phy::CalculateFsDsFrameSize ( )
{
  uint64_t tmp;
  uint32_t rst;

  tmp = ((uint64_t)m_dsLinkRate *  (uint64_t)m_dsFrameSlotSize)/ 1000000000;  //overall size in bytes
  tmp = tmp - m_dsPsbSize;
  tmp = (tmp * m_dsFecBlockDataSize) / m_dsFecBlockSize;
  
  rst = (uint32_t)tmp;

  return rst;
}

uint32_t 
Ngpon2Phy::CalculateUsPhyFrameSize ( )
{
  uint64_t tmp;
  uint32_t rst;

  //tmp = (((uint64_t)m_usLinkRate * (uint64_t)m_dsFrameSlotSize) / 1000000000)/4;  //overall size in TQ
  tmp = (((uint64_t)m_usLinkRate * (uint64_t)m_dsFrameSlotSize) / 1000000000)/16;  //overall size in TQ 
	// TQ: 2.5Gbps -> 10Gbps, yasunaga
  
  rst = (uint32_t)tmp;

  return rst;
}




}//namespace ns3
