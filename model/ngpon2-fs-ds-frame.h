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

#ifndef NGPON2_FS_DS_FRAME_H
#define NGPON2_FS_DS_FRAME_H

#include <vector>

#include "ngpon2-xgem-frame.h"
#include "ngpon2-fs-ds-header.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The downstream FS frame of NG-PON2.
 *
 * This class has fields corresponding to those in an FS downstream frame (the header and an array of packets/XGEM frames) 
 * as well as methods for serialization to and deserialization from a byte buffer.
 * It follows ITU-T G.989 recommendation.
 */
class Ngpon2FsDsFrame
{
  //the downstream frame size in XG-PON1 is 160Kbytes. Thus, 4000 should be enough even when packet size is very small.
  const static uint32_t NGPON21_MAX_XGEM_FRAMES_PER_DS_FRAME = 4000;

  //broadcast traffic is at most 10% of the downstream traffics
  const static uint32_t NGPON21_MAX_BROADCAST_XGEM_FRAMES_PER_DS_FRAME = 400;

public:
  /**
   * \brief Constructor
   */
  Ngpon2FsDsFrame ();
  virtual ~Ngpon2FsDsFrame ();

  /////////////////////////////////////////////////////////Xgem Frames related functions
  /**
   * \brief add a frame to the list of unicast xgem frame
   * \param frame the xgem frame to be added
   */
  void AddUnicastXgemFrame (const Ptr<Ngpon2XgemFrame>& frame);

  /**
   * \brief add a frame to the list of broadcast xgem frame
   * \param frame the broadcast xgem frame to be added
   */
  void AddBroadcastXgemFrame (const Ptr<Ngpon2XgemFrame>& frame);

  /**
   * \return the list of unicast frames of this downstream frame
   */
  std::vector<Ptr<Ngpon2XgemFrame> >& GetUnicastXgemFrames (void);

  /**
   * \return the list of broadcast frames of this downstream frame
   */
  std::vector<Ptr<Ngpon2XgemFrame> >& GetBroadcastXgemFrames (void);

  /**
   * \return the number of unicast frames in the downstream frame
   */
  uint32_t GetNUnicastXgemFrames (void) const;

  /**
   * \return the number of broadcast frames in the downstream frame
   */
  uint32_t GetNBroadcastXgemFrames (void) const;




  /**
   * \return the bitmap that specifies which onu is served in this downstream frame
   */
  std::vector<uint8_t>& GetBitmap (void);




  ////////////////////////////////////////////member variables accessors
  Ngpon2FsDsHeader& GetHeader ();




  //called by the receiver (ONU) to decide how to deserialize the packet burst.
  //the parameter is the overall size of the fs downstream frame
  void SetBurstSize (uint32_t size);




  /////////////////////////general operations for (de)serialization. In the first phase, we can just implement "GetSerializedSize".
  void Print (std::ostream &os) const;
  uint32_t GetSerializedSize (void) const;
  void Serialize (Buffer::Iterator start) const;
  uint32_t Deserialize (Buffer::Iterator start);




private:
  std::vector<Ptr<Ngpon2XgemFrame> > m_burst;           //The list of xgem frames. vector + reservation are used to save CPU.

  std::vector<Ptr<Ngpon2XgemFrame> > m_broadcastBurst;  //The list of xgem frames for broadcast traffics. vector + reservation are used to save CPU.

  Ngpon2FsDsHeader m_header;

  //META-data: the burst size (header included) set by the receiver. It is used to determine the end of deserialization.
  uint32_t  meta_burstSize;  

  std::vector<uint8_t> m_bitmap;                        //The bitmap used to specify which onu is served in the unicast xgem frames;

};




////////////////////////////////////////////////////INLINE Functions
inline Ngpon2FsDsHeader& 
Ngpon2FsDsFrame::GetHeader ()
{
  return m_header;
}

inline void 
Ngpon2FsDsFrame::SetBurstSize (uint32_t size)
{
  meta_burstSize = size;
}

inline void 
Ngpon2FsDsFrame::AddUnicastXgemFrame (const Ptr<Ngpon2XgemFrame>& frame)
{
  m_burst.push_back(frame);
}

inline void 
Ngpon2FsDsFrame::AddBroadcastXgemFrame (const Ptr<Ngpon2XgemFrame>& frame)
{
  m_broadcastBurst.push_back(frame);
}

inline std::vector<Ptr<Ngpon2XgemFrame> >& 
Ngpon2FsDsFrame::GetUnicastXgemFrames (void)
{
  return m_burst;
}

inline std::vector<Ptr<Ngpon2XgemFrame> >& 
Ngpon2FsDsFrame::GetBroadcastXgemFrames (void)
{
  return m_broadcastBurst;
}

inline uint32_t 
Ngpon2FsDsFrame::GetNUnicastXgemFrames (void) const
{
  return m_burst.size();
}

inline uint32_t 
Ngpon2FsDsFrame::GetNBroadcastXgemFrames (void) const
{
  return m_burst.size();
}

inline std::vector<uint8_t>& 
Ngpon2FsDsFrame::GetBitmap (void)
{
  return m_bitmap;
}




}; // namespace ns3

#endif // NGPON2_FS_DS_FRAME_H
