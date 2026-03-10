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

#ifndef NGPON2_ONU_CONN_MANAGER_FLEXIBLE_H
#define NGPON2_ONU_CONN_MANAGER_FLEXIBLE_H

#include "ngpon2-onu-conn-manager.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class instantiates Ngpon2OnuConnManager. It does not impose any relationship between alloc-id, xgem-port, onu-id, ipaddress, etc.
 */

class Ngpon2OnuConnManagerFlexible : public Ngpon2OnuConnManager
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuConnManagerFlexible ();
  virtual ~Ngpon2OnuConnManagerFlexible ();

  /**
   * \brief Add one Ngpon2TcontOnu to this ONU
   */
  virtual void AddOneUsTcont (const Ptr<Ngpon2TcontOnu>& tcont);

  /**
   * \brief get the tcont-onu based on alloc-id. 0: no found
   */
  virtual const Ptr<Ngpon2TcontOnu>& GetTcontById (uint16_t allocId);

  /**
   * \brief Add one upstream connection to this ONU
   * \param alloId the id of the T-CONT that this connection belongs to
   */
  virtual void AddOneUsConn (const Ptr<Ngpon2ConnectionSender>& conn, uint16_t allocId);

  /**
   * \brief find one upstream connection based on the source address of the packet to be transmitted.  0: not found
   */
  virtual const Ptr<Ngpon2ConnectionSender>& FindUsConnByAddress (const Address& addr);

  /**
   * \brief Add one downstream connection belonging to this ONU
   */
  virtual void AddOneDsConn (const Ptr<Ngpon2ConnectionReceiver>& conn);

  /**
   * \brief find one downstream connection based on XGEM port-id. 0: not found
   */
  virtual const Ptr<Ngpon2ConnectionReceiver>& FindDsConnByXgemPort (uint16_t port);




  ///////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




private:
  std::vector< Ptr<Ngpon2TcontOnu> > m_tconts;                               //T-CONTs; O(n)
  std::map< Address, Ptr<Ngpon2ConnectionSender> > m_usConnsAddressIndex;    //key == address; O(log n);

  std::vector< Ptr<Ngpon2ConnectionReceiver> > m_dsConns;                    //the downstream connections that belongs to this ONU; O(n)
  std::vector< Ptr<Ngpon2ConnectionReceiver> > m_broadcastConns;             //broadcast downstream connections; O(n)

  /* more variables may be needed */

};

}; // namespace ns3

#endif // NGPON2_ONU_CONN_MANAGER_FLEXIBLE_H
