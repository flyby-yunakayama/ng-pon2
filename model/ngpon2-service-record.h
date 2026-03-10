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

#ifndef NGPON2_SERVICE_RECORD_H
#define NGPON2_SERVICE_RECORD_H

#include <cstdlib>
#include <stack>

#include "ns3/simple-ref-count.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The service record of a connection/tcont, such as the time that it was served and the amount of transmitted or granted bandwidth.
 *        Note that this structure is allocated in a pool to avoid many calls of the cpu-intensive malloc.
 *
 */
class Ngpon2ServiceRecord : public SimpleRefCount<Ngpon2ServiceRecord>
{
  //used to allocate/free this structure from a pool for saving CPU.
  static bool m_poolEnabled;
  static std::stack<void*> m_pool;

public:

  /**
   * \brief Constructor
   */
  Ngpon2ServiceRecord ();
  virtual ~Ngpon2ServiceRecord ();

  /////////////////////////////////////////////////Member variable accessors
  /**
   * \brief set the time that a connection/tcont is served. Unit: nanosecond (since the beginning of the simulation)
   */
  void SetServedTime (uint64_t time);
  /**
   * \brief get the time that a connection/tcont is served. Unit: nanosecond (since the beginning of the simulation)
   */
  uint64_t GetServedTime () const;

  /**
   * \brief set the amount of bytes of a connection/tcont is served. 
   */
  void SetServedBytes (uint32_t bytes);

  /**
   * \brief get the amount of bytes of a connection/tcont is served. 
   */
  uint32_t GetServedBytes () const;

  //////////////////////////////////////Override new and delete to use a pool for avoiding to call malloc/free many times.
  void* operator new(size_t size) throw(const char*);
  void operator delete(void *p);

  //called before the end of simulation to avoid memory leakage.
  static void DisablePoolAllocation();




private:
  uint64_t  m_servedTime;       //the last time that this connection is served. unit: nanosecond
  uint32_t  m_servedBytes;      //the number of served bytes (bytes transmitted or bytes granted to one connection / tcont) in the last service.

  /* more variables may be needed */

  //disable users to call new[] and delete[].
  void* operator new[](size_t size) throw(const char*) 
  {
    void *p = malloc(size);
    if (!p) throw "Ngpon2ServiceRecord::operator new[]() error!!!";
    return p; 
  }
  void operator delete[](void *p) { free(p); }
};




//////////////////////////////////////////////////////INLINE Functions
inline void 
Ngpon2ServiceRecord::SetServedTime (uint64_t time)
{
  m_servedTime = time;
}
inline uint64_t 
Ngpon2ServiceRecord::GetServedTime () const
{
  return m_servedTime;
}

inline void 
Ngpon2ServiceRecord::SetServedBytes (uint32_t bytes)
{
  m_servedBytes = bytes;
}
inline uint32_t
Ngpon2ServiceRecord::GetServedBytes () const
{
  return m_servedBytes;
}




}; // namespace ns3

#endif // NGPON2_SERVICE_RECORD_H
