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

#ifndef NGPON2_US_BURST_H
#define NGPON2_US_BURST_H

#include <cstdlib>
#include <stack>

#include "pon-frame.h"
#include "ngpon2-psbu.h"
#include "ngpon2-fs-us-burst.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The upstream NGPON2 burst (FS burst plus PSBu).
 *
 * This class has fields corresponding to those in an NGPON2 upstream burst (FS burst + PSBu) 
 * as well as methods for serialization to and deserialization from a byte buffer.
 * It follows ITU-T G.987.3 recommendation.
 */
class Ngpon2UsBurst : public PonFrame
{
  //static uint64_t CREATED_US_BURST_NUM4DEBUG;
  //static uint64_t DELETED_US_BURST_NUM4DEBUG;

  //used to allocate this structure from a pool for saving CPU.
  static bool m_poolEnabled;
  static std::stack<void*> m_pool;

public:

  /**
   * \brief Constructor
   *
   */
  Ngpon2UsBurst ();
  virtual ~Ngpon2UsBurst ();

  //////////////////////////////////////member variables operators accessors
  /**
   * \brief get physical layer header
   */
  Ngpon2Psbu& GetPsbu ();

  /**
   * \brief get the content related with FS layer
   */
  Ngpon2FsUsBurst& GetFsUsBurst ();

  void SetChannelId (uint8_t channelId);
  uint8_t GetChannelId () const;
  
  /////////////////////////////////////////Override new and delete to use a pool for call malloc/free too many times.
  void* operator new(size_t size) throw(const char*);
  void operator delete(void *p);

  //called before the end of simulation to avoid memory leakage.
  static void DisablePoolAllocation();

  ///////////////////////////inherited from PonFrame. In the first phase, we can just implement "GetSerializedSize".
  virtual void Print (std::ostream &os) const;
  virtual uint32_t GetSerializedSize (void) const;
  virtual void Serialize (Buffer::Iterator start) const;
  virtual uint32_t Deserialize (Buffer::Iterator start);

private:
  uint8_t m_channelId;
  Ngpon2Psbu m_psbu;
  Ngpon2FsUsBurst m_fsUsBurst;

  //disable users to call new[] and delete[].
  void* operator new[](size_t size) throw(const char*) 
  {
    void *p = malloc(size);
    if (!p) throw "Ngpon2UsBurst::operator new[]() error!!!";
    return p; 
  }
  void operator delete[](void *p) { free(p); }
};




///////////////////////////////////////////////////INLINE Functions
inline Ngpon2Psbu&
Ngpon2UsBurst::GetPsbu ()
{
  return m_psbu;
}

inline Ngpon2FsUsBurst&
Ngpon2UsBurst::GetFsUsBurst ()
{
  return m_fsUsBurst;
}

inline void 
Ngpon2UsBurst::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2UsBurst::GetChannelId () const
{
  return m_channelId;
}

}; // namespace ns3

#endif // NGPON2_US_Burst_H
