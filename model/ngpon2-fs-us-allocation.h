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

#ifndef NGPON2_FS_US_Allocation_H
#define NGPON2_FS_US_Allocation_H

#include <cstdlib>
#include <stack>
#include <vector>

#include "ns3/simple-ref-count.h"

#include "ngpon2-xgem-frame.h"
#include "ngpon2-fs-dbru.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The per T-CONT payload in the upstream FS burst.
 *
 * This class has fields corresponding to those in the per T-CONT payload of the upstream FS burst. 
 * (the buffer occupancy report and an array of XGEM frames that belong to this T-CONT) 
 * as well as methods for serialization to and deserialization from a byte buffer.
 * It follows ITU-T G.989 recommendation.
 */
class Ngpon2FsUsAllocation : public SimpleRefCount<Ngpon2FsUsAllocation>
{
  //the largest burst size in XG-PON1 is 40Kbytes. Thus, 1000 should be enough even when packet size is very small.
  const static uint32_t NGPON21_MAX_XGEM_FRAMES_PER_US_ALLOCATION = 1000; 

  //static uint64_t CREATED_USALLOC_NUM4DEBUG;
  //static uint64_t DELETED_USALLOC_NUM4DEBUG;

  //used to allocate this structure from a pool for saving CPU.
  static bool m_poolEnabled;
  static std::stack<void*> m_pool;

public:

  /**
   * \brief Constructor
   */
  Ngpon2FsUsAllocation ();
  virtual ~Ngpon2FsUsAllocation ();




  /////////////////////////////////////////////////////Main Functions
  /**
   * \brief add a frame to the list
   * \param frame the Xgem frame to be added
   */
  void AddXgemFrame (const Ptr<Ngpon2XgemFrame>& frame);

  /**
   * \return the array (reference) of xgem frames that are payload of this US-ALLOCATION
   */
  std::vector<Ptr<Ngpon2XgemFrame> >& GetXgemFrames (void);

  /**
   * \return the number of xgem frames in this US-ALLOCATION
   */
  uint32_t GetNXgemFrames (void) const;




  //////////////////////////////////////////////member variables accessors
  void SetDbru (const Ptr<Ngpon2FsDbru>& dbru);
  void DeleteDbru ( );
  const Ptr<Ngpon2FsDbru>& GetDbru () const;
  bool DoesDbruExist () const;

  //called by the receiver (OLT) based on the corresponding BW_MAP for the purpose of deserialization.
  //OLT determines its existence based on the corresponding bwalloc.
  void SetDbruExist (bool exist);




  ///////////////////////////////////////////Override new and delete to use a pool for call malloc/free too many times.
  void* operator new(size_t size) throw(const char*);
  void operator delete(void *p);

  //called before the end of simulation to avoid memory leakage.
  static void DisablePoolAllocation();




  ///////////////////////////general operations for (de)serialization. In the first phase, we can just implement "GetSerializedSize".
  void Print (std::ostream &os) const;
  uint32_t GetSerializedSize (void) const;
  void Serialize (Buffer::Iterator start) const;
  uint32_t Deserialize (Buffer::Iterator start);

private:
  std::vector<Ptr<Ngpon2XgemFrame> > m_burst;  //The list of packets

  Ptr<Ngpon2FsDbru> m_dbru;   //Buffer occupancy report from ONU for the corresponding alloc-id.
                               //the existence of this reported is determined by BW map in the corresponding downstream frame.

  bool meta_dbruExist;         //Whether Dbru exist in this allocation; used for desrialization




  //disable users to call new[] and delete[].
  void* operator new[](size_t size) throw(const char*) 
  {
    void *p = malloc(size);
    if (!p) throw "Ngpon2FsUsAllocation::operator new[]() error!!!";
    return p; 
  }
  void operator delete[](void *p) { free(p); }

};




////////////////////////////////////////////////////////INLINE Functions

inline void 
Ngpon2FsUsAllocation::AddXgemFrame (const Ptr<Ngpon2XgemFrame>& frame)
{
  m_burst.push_back (frame);
}

inline std::vector<Ptr<Ngpon2XgemFrame> >& 
Ngpon2FsUsAllocation::GetXgemFrames (void)
{
  return m_burst;
}

inline uint32_t 
Ngpon2FsUsAllocation::GetNXgemFrames (void) const
{
  return m_burst.size();
}

inline void
Ngpon2FsUsAllocation::SetDbru (const Ptr<Ngpon2FsDbru>& dbru)
{
  m_dbru = dbru;
  meta_dbruExist = true;
}
inline void
Ngpon2FsUsAllocation::DeleteDbru ()
{
  m_dbru = 0;
  meta_dbruExist = false;
}
inline const Ptr<Ngpon2FsDbru>& 
Ngpon2FsUsAllocation::GetDbru () const
{
  return m_dbru;
}
inline bool 
Ngpon2FsUsAllocation::DoesDbruExist () const
{
  return meta_dbruExist;
}

inline void 
Ngpon2FsUsAllocation::SetDbruExist (bool exist)
{
  meta_dbruExist = exist;
}




}; // namespace ns3

#endif // NGPON2_FS_US_Allocation_H
