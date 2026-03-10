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

#ifndef NGPON2_FS_DBRU_H
#define NGPON2_FS_DBRU_H

#include <cstdlib>
#include <stack>

#include "ns3/simple-ref-count.h"
#include "ns3/buffer.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The buffer occupancy report used by NG-PON2 for DBA.
 *
 * This class has fields corresponding to those in a buffer occupancy report structure
 * used by NG-PON2's DBA scheme. This class also includes the methods for serialization 
 * to and deserialization from a byte buffer.
 * It follows ITU-T G.989 recommendation.
 *
 * Although there is no Alloc-ID in this class, OLT parses it according to the corresponding 
 * bandwidth allocation map, such as the timeslot for this Alloc-ID and the flag for asking 
 * queue occupancy report from the ONU.
 */

class Ngpon2FsDbru : public SimpleRefCount<Ngpon2FsDbru>
{
  //used to allocate this structure from a pool for saving CPU.
  static bool m_poolEnabled;
  static std::stack<void*> m_pool;

public:

  const static uint16_t NGPON2_FS_DBRU_LENGTH = 4;           //unit: byte

  /**
   * \brief Constructor
   */
  Ngpon2FsDbru ();
  Ngpon2FsDbru (uint32_t bufOcc);
  virtual ~Ngpon2FsDbru ();

  ///////////////////////////////////member variables accessors
  void SetBufOcc (uint32_t bufOcc);
  uint32_t GetBufOcc () const;

  void CalculateCrc ();
  bool VerifyCrc () const;

  //////////Copy Constructor
  Ngpon2FsDbru& operator=(const Ngpon2FsDbru &rhs);




  /////////////////////////////////////////META-data; time related; inline function
  void SetCreateTime (uint64_t time);  //set by ONU
  uint64_t GetCreateTime () const;

  void SetReceiveTime (uint64_t time); //set by OLT
  uint64_t GetReceiveTime () const;




  ///////////////////////////////////////////Override new and delete to use a pool for call malloc/free too many times.
  void* operator new(size_t size) throw(const char*);
  void operator delete(void *p);

  //called before the end of simulation to avoid memory leakage.
  static void DisablePoolAllocation();




  ////////////////////////////general operations for (de)serialization. In the first phase, we can just implement "GetSerializedSize".
  void Print (std::ostream &os) const;
  uint32_t GetSerializedSize (void) const;
  void Serialize (Buffer::Iterator start) const;
  uint32_t Deserialize (Buffer::Iterator start);




private:
  uint32_t  m_bufOcc;         //buffer occupancy. Len: 24 bits or 3 bytes.
  uint8_t   m_crc;            //for the purpose of error detection and correction purpose. Len: 1 byte


  //////////////META-data. unit: nanosecond
  uint64_t  meta_createTime;  //used at ONU-side
  uint64_t  meta_receiveTime; //used at OLT-side




  //disable users to call new[] and delete[].
  void* operator new[](size_t size) throw(const char*) 
  {
    void *p = malloc(size);
    if (!p) throw "Ngpon2FsDbru::operator new[]() error!!!";
    return p; 
  }
  void operator delete[](void *p) { free(p); }

};




///////////////////////////////////////////////INLINE Functions

inline void 
Ngpon2FsDbru::SetBufOcc (uint32_t bufOcc)
{
  m_bufOcc = bufOcc & 0x00ffffff;  //24bits
}
inline uint32_t 
Ngpon2FsDbru::GetBufOcc () const
{
  return m_bufOcc;
}

inline void 
Ngpon2FsDbru::CalculateCrc ()
{
  //leave alone for saving CPU
  return;
}
inline bool 
Ngpon2FsDbru::VerifyCrc () const
{
  return true;
}




inline void 
Ngpon2FsDbru::SetCreateTime (uint64_t time)
{
  meta_createTime = time;
}
inline uint64_t 
Ngpon2FsDbru::GetCreateTime () const
{
  return meta_createTime;
}

inline void 
Ngpon2FsDbru::SetReceiveTime (uint64_t time)
{
  meta_receiveTime = time;
}
inline uint64_t 
Ngpon2FsDbru::GetReceiveTime () const
{
  return meta_receiveTime;
}




}; // namespace ns3

#endif // NGPON2_FS_DBRU_H
