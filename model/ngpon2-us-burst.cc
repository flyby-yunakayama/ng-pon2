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

#include "ngpon2-us-burst.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2UsBurst");

namespace ns3 {

//uint64_t Ngpon2UsBurst::CREATED_US_BURST_NUM4DEBUG = 0;
//uint64_t Ngpon2UsBurst::DELETED_US_BURST_NUM4DEBUG = 0;

std::stack<void*> Ngpon2UsBurst::m_pool;   //initialize as one empty list;
bool Ngpon2UsBurst::m_poolEnabled = true;

Ngpon2UsBurst::Ngpon2UsBurst () : PonFrame ()
{
  /*
  CREATED_US_BURST_NUM4DEBUG++;
  if((CREATED_US_BURST_NUM4DEBUG % 1000) == 0)
  {
    std::cout << CREATED_US_BURST_NUM4DEBUG << " upstream bursts are created;  " << DELETED_US_BURST_NUM4DEBUG <<  " upstream bursts are deleted." <<std::endl;
  }
  */
}
Ngpon2UsBurst::~Ngpon2UsBurst ()
{
  //DELETED_US_BURST_NUM4DEBUG++;
}




void* 
Ngpon2UsBurst::operator new(size_t size) throw(const char*)
{
  void *p;
  if(m_poolEnabled == true && (!m_pool.empty()))
  {
    p = m_pool.top();
    m_pool.pop();  
    NS_LOG_INFO("allocated Ngpon2UsBurst through the pool!!!");
  }
  else
  {
    p = malloc(size);
    if (!p) throw "cannot allocate more memory from the system!!!";
    NS_LOG_INFO("allocated Ngpon2UsBurst through malloc!!!");
  }
  return p;
}

void 
Ngpon2UsBurst::operator delete(void *p)
{
  if(m_poolEnabled == true)
  {
    m_pool.push(p);
  }
  else free(p);
}

void 
Ngpon2UsBurst::DisablePoolAllocation()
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
Ngpon2UsBurst::Print (std::ostream &os)  const
{
  m_psbu.Print(os);
  m_fsUsBurst.Print(os);

  os << std::endl;

  return;
}

uint32_t 
Ngpon2UsBurst::GetSerializedSize (void) const
{
  uint32_t len;

  len = m_psbu.GetSerializedSize();
  len = len +  m_fsUsBurst.GetSerializedSize();

  return len;
}

void 
Ngpon2UsBurst::Serialize (Buffer::Iterator start) const
{
  m_psbu.Serialize(start);
  m_fsUsBurst.Serialize(start);

  return;
}

uint32_t 
Ngpon2UsBurst::Deserialize (Buffer::Iterator start)
{
  m_psbu.Deserialize(start);
  m_fsUsBurst.Deserialize(start);

  return GetSerializedSize ();
}

}; // namespace ns3
