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

#include "ngpon2-service-record.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2ServiceRecord");

namespace ns3 {

std::stack<void*> Ngpon2ServiceRecord::m_pool;   //initialize as one empty stack;
bool Ngpon2ServiceRecord::m_poolEnabled = true;

Ngpon2ServiceRecord::Ngpon2ServiceRecord ():
  m_servedTime(0),
  m_servedBytes(0)
{
}
Ngpon2ServiceRecord::~Ngpon2ServiceRecord ()
{
}




void* 
Ngpon2ServiceRecord::operator new(size_t size) throw(const char*)
{
  void *p;
  if(m_poolEnabled == true && (!m_pool.empty()))
  {
    p = m_pool.top();
    m_pool.pop();  
    NS_LOG_INFO("allocated Ngpon2ServiceRecord through the pool!!!");
  }
  else
  {
    p = malloc(size);
    if (!p) throw "cannot allocate more memory from the system!!!";
    NS_LOG_INFO("allocated Ngpon2ServiceRecord through malloc!!!");
  }
  return p;
}

void 
Ngpon2ServiceRecord::operator delete(void *p)
{
  if(m_poolEnabled == true)
  {
    m_pool.push(p);
  }
  else free(p);
}

void 
Ngpon2ServiceRecord::DisablePoolAllocation()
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




}; // namespace ns3
