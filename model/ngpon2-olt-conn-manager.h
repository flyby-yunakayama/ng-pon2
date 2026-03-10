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

#ifndef NGPON2_OLT_CONN_MANAGER_H
#define NGPON2_OLT_CONN_MANAGER_H

#include "ns3/address.h"

#include "ngpon2-olt-engine.h"
#include "ngpon2-olt-conn-per-onu.h"
#include "ngpon2-connection-sender.h"
#include "ngpon2-connection-receiver.h"
#include "ngpon2-tcont-olt.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class used to manage ONUs' downstream and upstream connections at OLT side. 
 *        It's one abstract class and several subclasses are implemented for flexibility or speed. 
 *
 */
class Ngpon2OltConnManager : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltConnManager ();
  virtual ~Ngpon2OltConnManager ();

  ///////////////////////////////////////////////////////////Main functions
  /**
   * \brief Add (find) one per-ONU structure; for management and extention
   */
  void AddOneOnu4Conns (const Ptr<Ngpon2OltConnPerOnu>& onu4Conns);
  const Ptr<Ngpon2OltConnPerOnu>& GetOneOnu4ConnsById (uint16_t onuId) const;

  /**
   * \brief Add one upstream TcontOlt for the ONU
   */
  void AddOneUsTcont (const Ptr<Ngpon2TcontOlt>& tcont, uint16_t onuId);
  
  /**
   * \brief Find TcontOlt based on Alloc-ID (inline function). 0: no found
   */
  const Ptr<Ngpon2TcontOlt>& GetTcontById (uint16_t allocId) const;

  /**
   * \brief Add one upstream connection based on the related IDs
   *        It is used to enable Ngpon2TcontOlt to calculate the aggregated QoS parameters. 
   *        It might also be used for management and further extension.
   */
  void AddOneUsConn (const Ptr<Ngpon2ConnectionReceiver>& conn, uint16_t allocId);

  /**
   * \brief Add one downstream connection
   */
  virtual void AddOneDsConn (const Ptr<Ngpon2ConnectionSender>& conn, bool isBroadcast, uint16_t onuId)=0;

  /**
   * \brief Find one downstream connection based on the destination address of the packet to be transmitted through ngpon2. 
   * \return the corresponding Ngpon2ConnectionSender; 0: no found
   */
  virtual const Ptr<Ngpon2ConnectionSender>& FindDsConnByAddress (const Address& addr)=0; 

  /**
   * \brief Find one broadcast downstream connection based on the destination address of the packet to be broadcasted through ngpon2. 
   * \return the corresponding Ngpon2ConnectionSender; 0: no found
   */
  virtual const Ptr<Ngpon2ConnectionSender>& FindBroadcastConnByAddress (const Address& addr) = 0;

  /**
   * \brief Find the downstream omci connection based on onu-id (inline function). 
   * \return the corresponding Ngpon2ConnectionSender; 0: no found
   */
  const Ptr<Ngpon2ConnectionSender>& FindDsOmciConnByOnuId (const uint16_t onuId) const ;

  /**
   * \brief Get the total number of ONUs
   */
  uint32_t GetNumberOfOnus ();

  /**
   * \brief Get the total number of T-CONTs
   */
  uint32_t GetNumberOfTconts ();

  /**
   * \brief Set the length of ip netmask for the network controlled by one onu.
   */
  void SetOnuNetmaskLen(uint8_t len);




  ////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




protected:
  //netmask length for the network controlled by ONUs
  uint8_t m_onuNetmaskLen;

  //used when mapping xgem-port of the low-layer xgem-frame to the corresponding connection (for per-onu connections).
  //In Ngpon2OltConnManagerSpeed, it is also used to map ip address of the upper-layer packet to the corresponding connection (for per-onu connections).
  std::vector< Ptr<Ngpon2ConnectionSender> > m_dsConnsPortIndex; //index == xgemPort;

  void AddOneBroadcastDsConnection (const Ptr<Ngpon2ConnectionSender>& conn);
  std::vector< Ptr<Ngpon2ConnectionSender> >& GetAllBroadcastDsConnections ();

private:

  //////////////////////////////////Note that m_broadcastConns and m_onus are used for management purpose only.
  //used to maintain the connections for traffics broadcasted to all ONUs.
  std::vector< Ptr<Ngpon2ConnectionSender> > m_broadcastConns;
  //ONU information and the downstream and upstream connections of the ONU are organized into Ngpon2OltConnPerOnu.
  std::vector< Ptr<Ngpon2OltConnPerOnu> > m_onus;

  ///////used to find T-CONT quickly. CPU vs memory tradeoff. index == alloc-id
  std::vector< Ptr<Ngpon2TcontOlt> > m_tconts;

  /* 
   * For scheduling the upstream connections, these Alloc-IDs should be organized according to their priorities.
   * For downstream connections, the similar state variables are also necessary.
   * With these list, it's much easier and faster to do scheduling.
   * Since we just put one pointer in the following lists, the memory overhead should be fine.
   * Hence, these Alloc-IDs and downstream connections are also maintained in Ngpon2OltDbaEngine and Ngpon2OltDsScheduler
   * according to their TCON type.
   */

  /* more variables may be needed */

};




///////////////////////////////////////////////INLINE Functions
inline void 
Ngpon2OltConnManager::SetOnuNetmaskLen(uint8_t len)
{ 
  m_onuNetmaskLen = len;
}

inline const Ptr<Ngpon2TcontOlt>& 
Ngpon2OltConnManager::GetTcontById (uint16_t allocId) const 
{
  NS_ASSERT_MSG((allocId<16384), "Alloc-ID is too large (unlawful)!!!");
  return m_tconts[allocId];
}

inline const Ptr<Ngpon2ConnectionSender>& 
Ngpon2OltConnManager::FindDsOmciConnByOnuId (const uint16_t onuId) const 
{
  NS_ASSERT_MSG((onuId<1023), "ONU-ID is too large (unlawful)!!!");
  return m_dsConnsPortIndex[onuId];
}

inline void 
Ngpon2OltConnManager::AddOneBroadcastDsConnection (const Ptr<Ngpon2ConnectionSender>& conn)
{
  m_broadcastConns.push_back(conn);
}
inline std::vector< Ptr<Ngpon2ConnectionSender> >& 
Ngpon2OltConnManager::GetAllBroadcastDsConnections ()
{
  return m_broadcastConns;
}




}; // namespace ns3

#endif // NGPON2_OLT_CONN_MANAGER_H
