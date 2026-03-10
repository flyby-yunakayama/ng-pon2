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

#ifndef NGPON2_ONU_CONN_MANAGER_SPEED_H
#define NGPON2_ONU_CONN_MANAGER_SPEED_H

#include "ngpon2-onu-conn-manager.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class instantiates Ngpon2OnuConnManager. It does impose several relationship between alloc-id, xgem-port, onu-id, ipaddress, etc.
 *        1. alloc-id values: (onu_id) + (0...15) * 1024. T-CONTs are organized by a vector whose length is 16.
 *        2. ds/us xgem-port values: onu_id + (0...63) * 1024. xgem-ports are organized by a vector whose length is 64.
 *        3. ipaddress: onuid + other bits + 6bits for identify each computer (xgem port) that belongs to this ONU.
 * onu-id: 10bits; xgem-port: 16bits; alloc-id: 14bits
 * Hence, for each ONU, the number of supported xgem-ports / t-conts must be less than 64 / 16 (should be enough for many scenarios).
 */
class Ngpon2OnuConnManagerSpeed : public Ngpon2OnuConnManager
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuConnManagerSpeed ();
  virtual ~Ngpon2OnuConnManagerSpeed ();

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
  std::vector< Ptr<Ngpon2TcontOnu> > m_tconts;                               //T-CONTs
  std::vector< Ptr<Ngpon2ConnectionSender> > m_usConns;                      //the upstream connections that belongs to this ONU

  std::vector< Ptr<Ngpon2ConnectionReceiver> > m_dsConns;                    //the downstream connections that belongs to this ONU
  std::vector< Ptr<Ngpon2ConnectionReceiver> > m_broadcastConns;             //broadcast downstream connections

  /* more variables may be needed */

};




}; // namespace ns3

#endif // NGPON2_ONU_CONN_MANAGER_SPEED_H
