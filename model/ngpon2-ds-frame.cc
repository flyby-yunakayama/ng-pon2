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

#include "ns3/ngpon2-ds-frame.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2DsFrame");

namespace ns3 {

//uint64_t Ngpon2DsFrame::CREATED_DS_FRAME_NUM4DEBUG = 0;
//uint64_t Ngpon2DsFrame::DELETED_DS_FRAME_NUM4DEBUG = 0;

std::stack<void*> Ngpon2DsFrame::m_pool;   //initialize as one empty stack;
bool Ngpon2DsFrame::m_poolEnabled = true;

Ngpon2DsFrame::Ngpon2DsFrame () : PonFrame()
{
  /*
  CREATED_DS_FRAME_NUM4DEBUG++;
  if((CREATED_DS_FRAME_NUM4DEBUG % 1000) == 0)
  {
    std::cout << CREATED_DS_FRAME_NUM4DEBUG << " downstream frames are created;  " << DELETED_DS_FRAME_NUM4DEBUG <<  " downstream frames are deleted." <<std::endl;
  }
  */
}
Ngpon2DsFrame::~Ngpon2DsFrame ()
{
  //DELETED_DS_FRAME_NUM4DEBUG++;
}




void* 
Ngpon2DsFrame::operator new(size_t size) throw(const char*)
{
  void *p;
  if(m_poolEnabled == true && (!m_pool.empty()))
  {
    p = m_pool.top();
    m_pool.pop();  
    NS_LOG_INFO("allocated Ngpon2DsFrame through the pool!!!");
  }
  else
  {
    p = malloc(size);
    if (!p) throw "cannot allocate more memory from the system!!!";
    NS_LOG_INFO("allocated Ngpon2DsFrame through malloc!!!");
  }
  return p;
}

void 
Ngpon2DsFrame::operator delete(void *p)
{
  if(m_poolEnabled == true)
  {
    m_pool.push(p);
  }
  else free(p);
}

void 
Ngpon2DsFrame::DisablePoolAllocation()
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




void
Ngpon2DsFrame::Print (std::ostream &os)  const
{
  m_psbd.Print(os);
  m_fsDsFrame.Print(os);
  os<<std::endl;

  return;
}

uint32_t Ngpon2DsFrame::GetSerializedSize (void) const
{
  uint32_t len;

  len = m_psbd.GetSerializedSize();
  len = len + m_fsDsFrame.GetSerializedSize();

  return len;
}

void Ngpon2DsFrame::Serialize (Buffer::Iterator start) const
{
  //TODO: serialization;
  return;
}

uint32_t Ngpon2DsFrame::Deserialize (Buffer::Iterator start)
{
  //TODO: deserialization;
  return GetSerializedSize ();
}

}; // namespace ns3
