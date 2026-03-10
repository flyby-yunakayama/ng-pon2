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

#ifndef NGPON2_DS_FRAME_H
#define NGPON2_DS_FRAME_H

#include <cstdlib>
#include <stack>

#include "pon-frame.h"
#include "ngpon2-psbd.h"
#include "ngpon2-fs-ds-frame.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The downstream NGPON2 frame (FS Frame plus PSBd). It is allocated from a pool to avoid too many calls of malloc.
 *
 * This class has fields corresponding to those in an NGPON2 downstream frame (the FS frame and PSBd) 
 * as well as methods for serialization to and deserialization from a byte buffer.
 * It follows ITU-T G.989 recommendation.
 */
class Ngpon2DsFrame : public PonFrame
{
  //static uint64_t CREATED_DS_FRAME_NUM4DEBUG;
  //static uint64_t DELETED_DS_FRAME_NUM4DEBUG;

  //used to allocate/free this class from a pool to save CPU.
  static bool m_poolEnabled;
  static std::stack<void*> m_pool;
public:

  /**
   * \brief Constructor
   */
  Ngpon2DsFrame ();
  virtual ~Ngpon2DsFrame ();

  ////////////////////////////////////////////////member variable accessors
  /**
   * \brief get physical layer header
   */
  Ngpon2Psbd& GetPsbd ();

  /**
   * \brief get the content related with FS layer
   */
  Ngpon2FsDsFrame& GetFsDsFrame ();

  void SetChannelId (uint8_t channelId);

  uint8_t GetChannelId () const;

  ///////////////////////////////////////////Override new and delete to use a pool for avoiding to call malloc/free too many times.
  void* operator new(size_t size) throw(const char*);
  void operator delete(void *p);

  //called before the end of simulation to avoid memory leakage.
  static void DisablePoolAllocation();

  /////////////////////////inherited from PonFrame. In the first phase, we can just implement "GetSerializedSize".
  virtual void Print (std::ostream &os) const;
  virtual uint32_t GetSerializedSize (void) const;
  virtual void Serialize (Buffer::Iterator start) const;
  virtual uint32_t Deserialize (Buffer::Iterator start);




private:
  uint8_t m_channelId;
  Ngpon2Psbd m_psbd;
  Ngpon2FsDsFrame m_fsDsFrame;




  //disable users to call new[] and delete[].
  void* operator new[](size_t size) throw(const char*) 
  {
    void *p = malloc(size);
    if (!p) throw "Ngpon2DsFrame::operator new[]() error!!!";
    return p; 
  }
  void operator delete[](void *p) { free(p); }

};




//////////////////////////////////////////////////////INLINE functions
inline Ngpon2Psbd& 
Ngpon2DsFrame::GetPsbd ()
{
  return m_psbd;
}

inline Ngpon2FsDsFrame&
Ngpon2DsFrame::GetFsDsFrame ()
{
  return m_fsDsFrame;
}

inline void 
Ngpon2DsFrame::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2DsFrame::GetChannelId () const
{
  return m_channelId;
}

}; // namespace ns3

#endif // NGPON2_DS_FRAME_H
