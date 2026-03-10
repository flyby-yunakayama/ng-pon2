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

#ifndef NGPON2_OLT_CONN_PER_ONU_H
#define NGPON2_OLT_CONN_PER_ONU_H

#include <vector>

#include "ns3/object.h"
#include "ns3/address.h"

#include "ngpon2-connection-sender.h"
#include "ngpon2-tcont-olt.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief This class is used at OLT-side. It contains the list of Ngpon2TcontOlt that belongs to the same ONU and the list of its downstream connections.
 *        Instead of using for (de)multiplexing, this class is used for future extention, some control plane functions for per-onu processing.
 *
 */
class Ngpon2OltConnPerOnu : public Object
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltConnPerOnu ();
  virtual ~Ngpon2OltConnPerOnu ();

  //////////////////////////////////////////////////////////////////////Main Interfaces
  //add connection and t-cont to this per-onu structure
  void AddOneUsTcont (const Ptr<Ngpon2TcontOlt>& tcont);
  void AddOneDsConn (const Ptr<Ngpon2ConnectionSender>& conn);

  uint32_t GetNumberOfTconts ();
  uint32_t GetNumberOfDsConns ();

  /////////////////////////////////////////////////////////////////Member variable accessor
  void SetOnuId (uint16_t onuId);
  uint16_t GetOnuId ();

  ////////////////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




private:
  uint16_t  m_onuId;                                         //the corresponding ONU-ID;

  std::vector< Ptr<Ngpon2TcontOlt> > m_tconts;                //tconts of the same onu that contains the list of upstream connections.
  std::vector< Ptr<Ngpon2ConnectionSender> > m_connections;   //the list of downstream connections that belongs to the same ONU.

  /* more variables may be needed */

};




///////////////////////////////////////////////////////////////INLINE Functions
inline void 
Ngpon2OltConnPerOnu::AddOneUsTcont (const Ptr<Ngpon2TcontOlt>& tcont)
{
  m_tconts.push_back (tcont);
}

inline void 
Ngpon2OltConnPerOnu::AddOneDsConn (const Ptr<Ngpon2ConnectionSender>& conn)
{
  m_connections.push_back (conn);
}

inline void 
Ngpon2OltConnPerOnu::SetOnuId (uint16_t onuId)
{
  m_onuId = onuId;
}
inline uint16_t 
Ngpon2OltConnPerOnu::GetOnuId ()
{
  return m_onuId;
}

inline uint32_t
Ngpon2OltConnPerOnu::GetNumberOfTconts ()
{
  return m_tconts.size();
}

inline uint32_t
Ngpon2OltConnPerOnu::GetNumberOfDsConns ()
{
  return m_connections.size();
}




}; // namespace ns3

#endif // NGPON2_OLT_CONN_PER_ONU_H
