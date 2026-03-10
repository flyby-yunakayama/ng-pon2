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

#ifndef NGPON2_TCONT_H
#define NGPON2_TCONT_H

#include <deque>

#include "ns3/object.h"

#include "ngpon2-fs-dbru.h"
#include "ngpon2-fs-bw-allocation.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief This class is used to represent one T-CONT, i.e., transmission container (specified by one Alloc-ID). 
 *        It contains the ids & connections and maintains the history (status reports and bandwidth allocation, etc.)
 *
 */
class Ngpon2Tcont : public Object
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2Tcont ();
  virtual ~Ngpon2Tcont ();

  /*buffer occupancy report related operations*/
  void AddNewBufOccupancyReport (const Ptr<Ngpon2FsDbru>& report);
  const Ptr<Ngpon2FsDbru>& GetOldestBufOccupancyReport () const;
  const Ptr<Ngpon2FsDbru>& GetLatestBufOccupancyReport () const;
  const std::deque< Ptr<Ngpon2FsDbru> >& GetAllBufOccupancyReports ();

  /* bandwidth allocation related operations */
  void AddNewBwAllocation (const Ptr<Ngpon2FsBwAllocation>& allocation);
  const Ptr<Ngpon2FsBwAllocation>& GetOldestBwAllocation () const;
  const Ptr<Ngpon2FsBwAllocation>& GetLatestBwAllocation () const;
  const std::deque < Ptr<Ngpon2FsBwAllocation> >& GetAllBwAllocations ();

  ////////////////////////////////////////////////Member variable accessors
  void SetAllocId (uint16_t allocId);
  uint16_t GetAllocId ( ) const;

  void SetOnuId (uint16_t onuId);
  uint16_t GetOnuId ( ) const;




  /////////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




protected:  //to be accessible by sub-classes

  uint16_t  m_allocId;                                 //alloc-id;
  uint16_t  m_onuId;                                   //onu-id;

  
  /**
   * Buffer occupancy report from ONU to OLT. It is a list of report (to support multiple thread DBA in the future).
   * It should be maintained at both ONU and OLT side. They may deduce data arrival rate based on change of queue occupancy and adapt correspondingly.
   */  
  std::deque < Ptr<Ngpon2FsDbru> >  m_bufOccupancyReports;

  /**
   * Sevice records of this Alloc-ID. It is a list of bandwidth allocation for this Alloc-ID (to support multiple thread DBA in the future).
   * It should be maintained at both ONU and OLT side.
   */
  std::deque < Ptr<Ngpon2FsBwAllocation> > m_bwAllocations;

  ////////just used to return one empty dbru or bwalloc
  Ptr<Ngpon2FsDbru> m_nullDbru;
  Ptr<Ngpon2FsBwAllocation> m_nullBwAlloc;




private:
  //////////////////////////////////////////////////////Clear history: operations are different at ONU and OLT.
  //remove based on create_time/receive_time
  virtual void ClearOldBufOccupancyReports (uint64_t time)=0;

  //remove based on create_time/receive_time
  virtual void ClearOldBandwidthAllocations (uint64_t time)=0;

  /* more variables may be needed */

};

///////////////////////////////////////////////////////////INLINE Functions
inline void 
Ngpon2Tcont::SetAllocId (uint16_t allocId)
{
  m_allocId = allocId;
}
inline uint16_t 
Ngpon2Tcont::GetAllocId ( ) const
{
  return m_allocId;
}

inline void 
Ngpon2Tcont::SetOnuId (uint16_t onuId)
{
  m_onuId = onuId;
}
inline uint16_t 
Ngpon2Tcont::GetOnuId ( ) const
{
  return m_onuId;
}

inline void 
Ngpon2Tcont::AddNewBufOccupancyReport (const Ptr<Ngpon2FsDbru>& report)
{
  m_bufOccupancyReports.push_back(report);
}

inline const Ptr<Ngpon2FsDbru>& 
Ngpon2Tcont::GetOldestBufOccupancyReport () const
{
  if(m_bufOccupancyReports.size() > 0) return m_bufOccupancyReports.front();
  else return m_nullDbru;
}
inline const Ptr<Ngpon2FsDbru>& 
Ngpon2Tcont::GetLatestBufOccupancyReport () const
{
  if(m_bufOccupancyReports.size() > 0) return m_bufOccupancyReports.back();
  else return m_nullDbru;
}

inline const std::deque< Ptr<Ngpon2FsDbru> >& 
Ngpon2Tcont::GetAllBufOccupancyReports ()
{
  return m_bufOccupancyReports;
}

inline void 
Ngpon2Tcont::AddNewBwAllocation (const Ptr<Ngpon2FsBwAllocation>& allocation)
{
  m_bwAllocations.push_back(allocation);
}

inline const Ptr<Ngpon2FsBwAllocation>& 
Ngpon2Tcont::GetOldestBwAllocation () const
{
  if(m_bwAllocations.size() > 0) return m_bwAllocations.front();
  else return m_nullBwAlloc;
}
inline const Ptr<Ngpon2FsBwAllocation>& 
Ngpon2Tcont::GetLatestBwAllocation () const
{
  if(m_bwAllocations.size() > 0) return m_bwAllocations.back();
  else return m_nullBwAlloc;
}

inline const std::deque < Ptr<Ngpon2FsBwAllocation> >& 
Ngpon2Tcont::GetAllBwAllocations ()
{
  return m_bwAllocations;
}

}; // namespace ns3

#endif // NGPON2_TCONT_H
