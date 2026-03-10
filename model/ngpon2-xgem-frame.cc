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
#include <math.h>

#include "ns3/log.h"

#include "ngpon2-xgem-frame.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2XgemFrame");

namespace ns3 {

//uint64_t Ngpon2XgemFrame::CREATED_XGEM_FRAME_NUM4DEBUG = 0;
//uint64_t Ngpon2XgemFrame::DELETED_XGEM_FRAME_NUM4DEBUG = 0;

std::stack<void*> Ngpon2XgemFrame::m_pool;   //initialize as one empty list;
bool Ngpon2XgemFrame::m_poolEnabled = true;

Ngpon2XgemFrame::Ngpon2XgemFrame () 
  : m_type(NGPON2_XGEM_FRAME_SHORT_IDLE), m_data(0)
{
  /*
  CREATED_XGEM_FRAME_NUM4DEBUG++;
  if((CREATED_XGEM_FRAME_NUM4DEBUG % 1000) == 0)
  {
    std::cout << CREATED_XGEM_FRAME_NUM4DEBUG << " xgem frames are created;  " << DELETED_XGEM_FRAME_NUM4DEBUG <<  " xgem frames are deleted." <<std::endl;
  }
  */
}
Ngpon2XgemFrame::~Ngpon2XgemFrame ()
{
  //DELETED_XGEM_FRAME_NUM4DEBUG++;
}




void* 
Ngpon2XgemFrame::operator new(size_t size) throw(const char*)
{
  void *p;
  if(m_poolEnabled == true && (!m_pool.empty()))
  {
    p = m_pool.top();
    m_pool.pop();  
    NS_LOG_INFO("allocated Ngpon2XgemFrame through the pool!!!");
  }
  else
  {
    p = malloc(size);
    if (!p) throw "cannot allocate more memory from the system!!!";
    NS_LOG_INFO("allocated Ngpon2XgemFrame through malloc!!!");
  }
  return p;
}

void 
Ngpon2XgemFrame::operator delete(void *p)
{
  if(m_poolEnabled == true)
  {
    m_pool.push(p);
  }
  else free(p);
}

void 
Ngpon2XgemFrame::DisablePoolAllocation()
{
  void *p;

  m_poolEnabled = false;

  while (!m_pool.empty())
  {
    p = m_pool.top();
    free(p);
    m_pool.pop();
  }
}

uint32_t 
Ngpon2XgemFrame::GetPaddedPayloadSize(uint32_t payloadSize)
{
  uint32_t pLen;
  if(payloadSize>=8) pLen = 4*ceil((float)payloadSize/4);
  else if(payloadSize>0) pLen = 8;
  else pLen = 0;
  
  return pLen;
}

void
Ngpon2XgemFrame::Print (std::ostream &os)  const
{

  if(m_type == NGPON2_XGEM_FRAME_SHORT_IDLE) os << " SHORT-IDLE-XGEM-FRAME ";
  else if (m_type == NGPON2_XGEM_FRAME_LONG_IDLE)
  {
    os << " LONG-IDLE-XGEM-FRAME: " << GetSerializedSize() << " bytes ";
  } else
  {  
    os << " LONG-IDLE-XGEM-FRAME: " << GetSerializedSize() << " bytes " << std::endl;
    m_header.Print(os);
    m_data->Print(os);
  }

  os << std::endl;

  return;
}

uint32_t 
Ngpon2XgemFrame::GetSerializedSize (void) const
{
  if(m_type == NGPON2_XGEM_FRAME_SHORT_IDLE) return 4;
  else 
  {
    uint32_t len = m_header.GetPli ();
    len = GetPaddedPayloadSize(len);
    len += Ngpon2XgemHeader::NGPON2_XGEM_HEADER_LENGTH;
    return len;
  }
}

void 
Ngpon2XgemFrame::Serialize (Buffer::Iterator start) const
{
  return;
}

uint32_t 
Ngpon2XgemFrame::Deserialize (Buffer::Iterator start)
{
  return GetSerializedSize ();
}

}; // namespace ns3
