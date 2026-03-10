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

#ifndef NGPON2_FS_DS_HEADER_H
#define NGPON2_FS_DS_HEADER_H

#include "ns3/buffer.h"

#include "ngpon2-fs-bwmap.h"
#include "ngpon2-fs-ploam.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The header for the FS downstream frame used by NG-PON2.
 *
 * This class has fields corresponding to those in an FS downstream frame header as well as
 * methods for serialization to and deserialization from a byte buffer.
 * It follows ITU-T G.989 recommendation.
 */
class Ngpon2FsDsHeader
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2FsDsHeader ();
  virtual ~Ngpon2FsDsHeader ();

  ///////////////////////////////////////////////////Member variable accessors
  bool AddPloam (const Ptr<Ngpon2FsPloam>& ploam);
  const Ptr<Ngpon2FsPloam>& GetPloamByIndex (uint16_t index) const;
  uint32_t GetPloamCount () const;

  void SetBwmap (const Ptr<Ngpon2FsBwmap>& map);
  const Ptr<Ngpon2FsBwmap>& GetBwmap ( ) const;
  uint32_t GetBwMapLen () const;

  void CalculateHec ();
  bool VerifyHec () const;

  //////////////////////////general operations for (de)serialization. In the first phase, we can just implement "GetSerializedSize".
  void Print (std::ostream &os) const;
  uint32_t GetSerializedSize (void) const;
  void Serialize (Buffer::Iterator start) const;
  uint32_t Deserialize (Buffer::Iterator start);

private:
  //The following two variables exist in the real header. For simulation, we may refer to the corresponding vectors directly
  //In simulation, they are mainly used for deserialization
  uint32_t  m_bwmapLen;         //the number of allocation structures in BwMap. Len: 11bits
  uint32_t  m_ploamCount;       //the number of PLOAM messages in this frame. Len: 8 bits

  uint32_t  m_hec;              //for the purpose of error detection and correction. Len: 13 bits
                                //4 bytes overall

  Ptr<Ngpon2FsBwmap> m_bwmap;  //BW map for DBA

  std::vector< Ptr<Ngpon2FsPloam> > m_ploams;        //PLOAM messages
};




////////////////////////////////////////////////////INLINE Functions
inline bool 
Ngpon2FsDsHeader::AddPloam (const Ptr<Ngpon2FsPloam>& ploam)
{
  NS_ASSERT_MSG((m_ploams.size()<256), "the number of PLOAM message exceeds 256!!!");  
  m_ploams.push_back(ploam);
  return true;
}
inline const Ptr<Ngpon2FsPloam>& 
Ngpon2FsDsHeader::GetPloamByIndex (uint16_t index) const
{
  NS_ASSERT_MSG((index < m_ploams.size()), "the index is too large!!!");  
  return m_ploams[index];
}
inline uint32_t 
Ngpon2FsDsHeader::GetPloamCount () const
{
  return m_ploams.size();
}

inline void 
Ngpon2FsDsHeader::SetBwmap (const Ptr<Ngpon2FsBwmap>& map)
{
  m_bwmap = map;
}
inline const Ptr<Ngpon2FsBwmap>&
Ngpon2FsDsHeader::GetBwmap ( ) const
{
  return m_bwmap;
}

inline uint32_t 
Ngpon2FsDsHeader::GetBwMapLen () const
{
  return m_bwmap->GetNumberOfBwAllocation();
}

inline void 
Ngpon2FsDsHeader::CalculateHec ()
{
  //leave blank for saving CPU
  return;
}
inline bool 
Ngpon2FsDsHeader::VerifyHec () const
{
  return true;
}




}; // namespace ns3

#endif // NGPON2_FS_DS_HEADER_H
