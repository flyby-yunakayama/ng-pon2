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

#ifndef NGPON2_OLT_CONN_MANAGER_FLEXIBLE_H
#define NGPON2_OLT_CONN_MANAGER_FLEXIBLE_H

#include "ngpon2-olt-conn-manager.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class instantiates Ngpon2OltConnManager. It does not impose any constraint between address and onuId/XgemPort;
 */
class Ngpon2OltConnManagerFlexible : public Ngpon2OltConnManager
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltConnManagerFlexible ();
  virtual ~Ngpon2OltConnManagerFlexible ();

  /**
   * \brief Add one downstream connection
   */
  virtual void AddOneDsConn (const Ptr<Ngpon2ConnectionSender>& conn, bool isBroadcast, uint16_t onuId);

  /**
   * \brief Find one downstream connection based on the destination address of the packet to be transmitted through ngpon2. 
   * \return the corresponding Ngpon2ConnectionSender; 0: no found
   */
  virtual const Ptr<Ngpon2ConnectionSender>& FindDsConnByAddress (const Address& addr);

  /**
   * \brief Find one broadcast downstream connection based on the destination address of the packet to be broadcasted through ngpon2. 
   * \return the corresponding Ngpon2ConnectionSender; 0: no found
   */
  virtual const Ptr<Ngpon2ConnectionSender>& FindBroadcastConnByAddress (const Address& addr);

  ////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  //used when mapping ip address of the upper-layer packet to the corresponding connection (for both broadcast and per-onu ds connections).
  //key = address, value = Ptr<Ngpon2ConnectionSender>; Performance: O(log n);
  std::map< Address, Ptr<Ngpon2ConnectionSender> > m_dsConnsAddressIndex;

};




}; // namespace ns3

#endif // NGPON2_OLT_CONN_MANAGER_FLEXIBLE_H
