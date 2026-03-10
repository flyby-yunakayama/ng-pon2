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

#ifndef NGPON2_FS_US_HEADER_H
#define NGPON2_FS_US_HEADER_H

#include "ns3/ptr.h"

#include "ns3/ngpon2-fs-ploam.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The header for the FS upstream burst used by NG-PON2.
 *
 * This class has fields corresponding to those in an FS upstream burst header as well as
 * methods for serialization to and deserialization from a byte buffer.
 * It follows ITU-T G.989 recommendation.
 */
class Ngpon2FsUsHeader
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2FsUsHeader ();
  virtual ~Ngpon2FsUsHeader ();

  ///////////////////////////////////////////////////Member variables accessors
  void SetOnuId (uint16_t onuId);
  uint16_t GetOnuId() const;

  void SetPloamQueueStatus (bool nonEmpty); //The MSB bit of m_ind. False---empty, true---nonEmpty
  bool GetPloamQueueStatus () const;

  void SetDgFlag (bool error); //The LSB bit of m_ind, dying gasp. true---error. false---normal
  bool GetDgFlag () const;

  /**
   * \brief Set Ploam message in the header. Note that there is at most one PLOAM message per upstream burst
   * \param ploam the Ploam messge in this header
   */
  void SetPloam (const Ptr<Ngpon2FsPloam>& ploam);

  /**
   * \brief Get Ploam message in the header.
   * \return the Ploam messge in this header (0 indicates that there is no Ploam message)
   */
  const Ptr<Ngpon2FsPloam>& GetPloam () const;

  //meta-info used for deserialization
  bool DoesPloamExist () const;
  void SetPloamExist (bool exist);

  //HEC related operations. leave BLANK for saving CPU
  void CalculateHec ();
  bool VerifyHec () const;




  /////////////////////////general operations for (de)serialization. In the first phase, we can just implement "GetSerializedSize".
  void Print (std::ostream &os) const;
  uint32_t GetSerializedSize (void) const;
  void Serialize (Buffer::Iterator start) const;
  uint32_t Deserialize (Buffer::Iterator start);

private:
  uint16_t  m_onuId;             //ONU-ID. Len: 10bits
  uint16_t  m_ind;               //Flags. Len: 9 bits; MSB---ploam exist at ONU; LSB---dying gasp status at ONU.

  uint16_t  m_hec;               //for the purpose of error detection and correction. Len: 13 bits
                                 //4 bytes overall

  Ptr<Ngpon2FsPloam>  m_ploam;  //PLOAM message
  bool meta_ploamExist;          //META-data: whether one PLOAM message is included in this upstream burst. used for deserialization at OLT-side.
                                 //At OLT side, the existence of PLOAM is determined by BW Map of the corresponding downstream frame

};




////////////////////////////////////////////////////////////INLINE Functions
inline void 
Ngpon2FsUsHeader::SetOnuId (uint16_t onuId)
{
  m_onuId = onuId & 0x03ff;  //10bits
}
inline uint16_t
Ngpon2FsUsHeader::GetOnuId() const
{
  return m_onuId;
}

inline void 
Ngpon2FsUsHeader::SetPloamQueueStatus (bool nonEmpty) //The MSB bit of m_ind
{
  if(nonEmpty) m_ind = 0x0100 | m_ind;
  else m_ind = 0x0000 | m_ind;
}
inline bool 
Ngpon2FsUsHeader::GetPloamQueueStatus () const
{
  uint16_t tmp;
  tmp = m_ind & 0x0100;
  if(tmp == 0) return false;
  else return true;
}

inline void 
Ngpon2FsUsHeader::SetDgFlag (bool error) //The LSB bit of m_ind
{
  if(error) m_ind = 0x0001 | m_ind;
  else m_ind = 0x0000 | m_ind;
}
inline bool 
Ngpon2FsUsHeader::GetDgFlag () const
{
  uint16_t tmp;
  tmp = m_ind & 0x0001;
  if(tmp == 0) return false;
  else return true;
}

inline void 
Ngpon2FsUsHeader::SetPloam (const Ptr<Ngpon2FsPloam>& ploam)
{
  m_ploam = ploam;
  meta_ploamExist = true;
}
inline const Ptr<Ngpon2FsPloam>& 
Ngpon2FsUsHeader::GetPloam () const
{
  return m_ploam;
}

inline bool 
Ngpon2FsUsHeader::DoesPloamExist () const
{
  return meta_ploamExist;
}
inline void Ngpon2FsUsHeader::SetPloamExist (bool exist)
{
  meta_ploamExist = exist;
}

inline void 
Ngpon2FsUsHeader::CalculateHec ()
{
  //leave blank for saving CPU.
}
inline bool 
Ngpon2FsUsHeader::VerifyHec () const
{
  return true;
}




}; // namespace ns3

#endif // NGPON2_FS_US_HEADER_H
