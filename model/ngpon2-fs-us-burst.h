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

#ifndef NGPON2_FS_US_BURST_H
#define NGPON2_FS_US_BURST_H

#include <deque>

#include "ngpon2-fs-us-header.h"
#include "ngpon2-fs-us-allocation.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The upstream FS burst of NG-PON2.
 *
 * This class has fields corresponding to those in an FS upstream burst
 * (the header, the trailer, and an array of allocation that is an array of XGEM frames) 
 * as well as methods for serialization to and deserialization from a byte buffer.
 * It follows ITU-T G.989 recommendation.
 */
class Ngpon2FsUsBurst
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2FsUsBurst ();
  virtual ~Ngpon2FsUsBurst ();

  /*Operations related with US Allocations*/
  void AddUsAllocation (const Ptr<Ngpon2FsUsAllocation>& alloc);
  uint16_t GetUsAllocationCount () const;
  const Ptr<Ngpon2FsUsAllocation>& GetUsAllocationByIndex (uint16_t index);

  /**
   * \brief get FsUsHeader of the upstream burst
   */
  Ngpon2FsUsHeader& GetHeader ();

  /**
   * \brief trailer related operations. leave BLANK for saving CPU.
   */  
  void CalculateTrailer ();
  uint32_t GetTrailer () const;

  ////////////////////////////////////general operations for (de)serialization. In the first phase, we can just implement "GetSerializedSize".
  void Print (std::ostream &os) const;
  uint32_t GetSerializedSize (void) const;
  void Serialize (Buffer::Iterator start) const;
  uint32_t Deserialize (Buffer::Iterator start);




private:
  Ngpon2FsUsHeader m_header;
  std::deque< Ptr<Ngpon2FsUsAllocation> > m_allocations;

  uint32_t m_trailer;  //used to estimate BER; when FEC is used, BER should be estimated based on FEC decoding result.
};




//////////////////////////////////////////////////INLINE Functions

inline void 
Ngpon2FsUsBurst::AddUsAllocation (const Ptr<Ngpon2FsUsAllocation>& alloc)
{
  m_allocations.push_back(alloc);
}
inline uint16_t 
Ngpon2FsUsBurst::GetUsAllocationCount () const
{
  return  m_allocations.size();
}
inline const Ptr<Ngpon2FsUsAllocation>& 
Ngpon2FsUsBurst::GetUsAllocationByIndex (uint16_t index)
{
  NS_ASSERT_MSG((index < m_allocations.size()), "index is too large!!!");
  return m_allocations[index];
}

inline Ngpon2FsUsHeader& 
Ngpon2FsUsBurst::GetHeader ()
{
  return m_header;
}

inline void 
Ngpon2FsUsBurst::CalculateTrailer ()
{
  //leave alone for saving CPU
  return;
}
inline uint32_t 
Ngpon2FsUsBurst::GetTrailer () const
{
  return m_trailer;
}




}; // namespace ns3

#endif // NGPON2_FS_US_Burst_H
