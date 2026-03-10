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

#ifndef NGPON2_TCONT_ONU_H
#define NGPON2_TCONT_ONU_H

#include "ngpon2-tcont.h"

#include "ngpon2-connection-sender.h"
#include "ngpon2-fs-dbru.h"
#include "ngpon2-fs-bwmap.h"




namespace ns3 {

class Ngpon2OnuUsScheduler;

/**
 * \ingroup ngpon2
 * \brief This class is used at ONU-side. It contains the list of (sender)connections that belongs to the Alloc-ID. 
 *        There is also one per-ALLOC-ID upstream scheduler.
 *
 */
class Ngpon2TcontOnu : public Ngpon2Tcont
{

public:

  /**
   * \brief Constructor
   */
  Ngpon2TcontOnu ();
  virtual ~Ngpon2TcontOnu ();

  /////////////////////////////////////////////////////////MAIN Interfaces

  //called when buffer occupancy report need to be sent
  //the generated report is also put into the history list.
  Ptr<Ngpon2FsDbru> PrepareBufOccupancyReport ( );

  //called when one bandwidth allocation is received from OLT. time: receiving time
  void ReceiveBwAllocation (const Ptr<Ngpon2FsBwAllocation>& allocation, uint64_t time);

  /**
   * \brief  add one connection into the alloc-id. 
   * \param  conn the connection to be added.
   */
  void AddOneConnection (const Ptr<Ngpon2ConnectionSender>& conn);

  /////////////////////////////////INLINE Functions
  /**
   * \brief  get connection based on index
   * \return the connection whose index in the vector equals to the parameter
   * \param  index the index of the connection to be returned
   */
  const Ptr<Ngpon2ConnectionSender>& GetConnByIndex (uint32_t index) const;

  //return the number of connections in this alloc
  uint32_t GetConnNumber ( ) const;

  ////////////////////////////////////////////////////////Scheduler accessor
  const Ptr<Ngpon2OnuUsScheduler>& GetOnuUsScheduler ( ) const; 
  void SetOnuUsScheduler (const Ptr<Ngpon2OnuUsScheduler>& ussScheduler);




  ///////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  //Connections of the same alloc-id. They should have the same T-CON type
  //We assume that there are a very few number connections in each ALLOC-ID.
  //Thus, a vector is used here. and the connection will be searched sequentially.
  std::vector< Ptr<Ngpon2ConnectionSender> > m_connections;

  Ptr<Ngpon2OnuUsScheduler> m_usScheduler;   //scheduler for connections belong to the same ALLOC-ID.

  //////////////////////////////////////////////////////Clear history
  //remove based on create_time
  virtual void ClearOldBufOccupancyReports (uint64_t time);

  //remove based on receive_time
  virtual void ClearOldBandwidthAllocations (uint64_t time);

};




//////////////////////////////////////////////////////////INLINE Functions
inline const Ptr<Ngpon2ConnectionSender>& 
Ngpon2TcontOnu::GetConnByIndex (uint32_t index) const
{
  NS_ASSERT_MSG((index < m_connections.size()), "Index is too large!!!");
  return m_connections[index];
}

inline uint32_t 
Ngpon2TcontOnu::GetConnNumber ( ) const
{
  return m_connections.size();
}

}; // namespace ns3

#endif // NGPON2_TCONT_ONU_H
