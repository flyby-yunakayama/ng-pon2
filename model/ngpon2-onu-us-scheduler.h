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

#ifndef NGPON2_ONU_US_SCHEDULER_H
#define NGPON2_ONU_US_SCHEDULER_H

#include "ngpon2-tcont-onu.h"
#include "ngpon2-onu-dwa-monitor.h"

#include "ngpon2-connection-sender.h"
#include "ngpon2-fs-dbru.h"
#include "ngpon2-fs-bw-allocation.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief This class is responsible to carry out upstream scheduling (among connections of the same T-CONT).
 *        Each T-CONT at ONU side should have one object of this class. 
 *        It's one abstract class and sub-classes are implemented for different scheduling schemes.
 *
 */
class Ngpon2OnuUsScheduler : public Object
{

public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuUsScheduler ();
  virtual ~Ngpon2OnuUsScheduler ();

  //////////////////////////////////////////Main Interfaces 

  /**
   * \brief  Get the connection whose packets will be sent in this upstream burst. 
   *         It implements the scheduling for upstream connections that belong to the same T-CONT.
   * \return the connection to be served. 0: all connections have no data to send. (unit: byte)
   * \param  amountToServe used to return the amount of data to be transmitted for this connection. must be 4-bytes aligned.
   */  
  virtual const Ptr<Ngpon2ConnectionSender>  SelectConnToServe (uint32_t* amountToServe, uint32_t payloadLength, uint32_t currentPayloadSize)=0;

  ///////////////////////////////////////////////////////AllocOnu accessor
  const Ptr<Ngpon2TcontOnu>& GetTcontOnu ( ) const; 
  void SetTcontOnu (const Ptr<Ngpon2TcontOnu>& tcont);

  const Ptr<Ngpon2OnuDwaEngine>& GetDwaEngine ( ) const;
  void SetDwaEngine (const Ptr<Ngpon2OnuDwaEngine>& onuDwaEngine);

  ///////////////////////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

protected:
  Ptr<Ngpon2TcontOnu> m_tcontOnu;
  Ptr<Ngpon2OnuDwaEngine> m_onuDwaEngine;

  Ptr<Ngpon2ConnectionSender> m_nullConn;  //return a null conn

};

inline const Ptr<Ngpon2OnuDwaEngine>& 
Ngpon2OnuUsScheduler::GetDwaEngine ( ) const
{
  NS_ASSERT_MSG((m_onuDwaEngine!=0), "Dwa Engine has not been set yet.");
  return m_onuDwaEngine;
}
inline void 
Ngpon2OnuUsScheduler::SetDwaEngine (const Ptr<Ngpon2OnuDwaEngine>& onuDwaEngine)
{
  m_onuDwaEngine = onuDwaEngine;
}

}; // namespace ns3

#endif // NGPON2_ONU_US_SCHEDULER_H
