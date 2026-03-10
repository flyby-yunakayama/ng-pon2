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

#include "ngpon2-fs-dbru.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2FsDbru");

namespace ns3 {

std::stack<void*> Ngpon2FsDbru::m_pool;   //initialize as one empty stack;
bool Ngpon2FsDbru::m_poolEnabled = true;

Ngpon2FsDbru::Ngpon2FsDbru ()
  : m_bufOcc (0x00000000),
    m_crc (0x00)
{
  meta_createTime = 0;
  meta_receiveTime = 0;
}
Ngpon2FsDbru::Ngpon2FsDbru (uint32_t bufOcc)
{
  m_bufOcc = bufOcc & 0x00ffffff;  //24bits
  CalculateCrc ();

  meta_createTime = 0;
  meta_receiveTime = 0;
}
Ngpon2FsDbru::~Ngpon2FsDbru ()
{
}




Ngpon2FsDbru& 
Ngpon2FsDbru::operator=(const Ngpon2FsDbru &rhs)
{
  this->m_bufOcc = rhs.m_bufOcc;
  this->m_crc = rhs.m_crc;

  this->meta_createTime = rhs.meta_createTime;
  this->meta_receiveTime = rhs.meta_receiveTime;

  return *this;
}




void* 
Ngpon2FsDbru::operator new(size_t size) throw(const char*)
{
  void *p;
  if(m_poolEnabled == true && (!m_pool.empty()))
  {
    p = m_pool.top();
    m_pool.pop();  
    NS_LOG_INFO("allocated Ngpon2FsDbru through the pool!!!");
  }
  else
  {
    p = malloc(size);
    if (!p) throw "cannot allocate more memory from the system!!!";
    NS_LOG_INFO("allocated Ngpon2FsDbru through malloc!!!");
  }
  return p;
}

void 
Ngpon2FsDbru::operator delete(void *p)
{
  if(m_poolEnabled == true)
  {
    m_pool.push(p);
  }
  else free(p);
}

void 
Ngpon2FsDbru::DisablePoolAllocation()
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
Ngpon2FsDbru::Print (std::ostream &os)  const
{
  os << " Create-Time=" << meta_createTime;
  os << " Receive-Time=" << meta_receiveTime << std::endl;
  os << " BufOccupancy=" << (uint32_t)m_bufOcc;

  os.setf(std::ios::hex, std::ios::basefield);
  os << " CRC=" << (uint16_t)m_crc;
  os.unsetf(std::ios::hex);

  os << std::endl;

  return;
}

uint32_t Ngpon2FsDbru::GetSerializedSize (void) const
{
  return NGPON2_FS_DBRU_LENGTH;  //8 bytes;
}

void Ngpon2FsDbru::Serialize (Buffer::Iterator start) const
{
  //leave alone in first phase
  return;
}

uint32_t Ngpon2FsDbru::Deserialize (Buffer::Iterator start)
{
  //leave alone in first phase
  return GetSerializedSize ();
}

}; // namespace ns3
