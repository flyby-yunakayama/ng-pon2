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

#ifndef NGPON2_OLT_DS_SCHEDULER_H
#define NGPON2_OLT_DS_SCHEDULER_H

#include "ns3/object.h"

#include "ngpon2-olt-engine.h"
#include "ngpon2-connection-sender.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class used to schedule the downstream connections at OLT side. It is one abstract class.
 */
class Ngpon2OltDsScheduler : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltDsScheduler ();
  virtual ~Ngpon2OltDsScheduler ();

  /**
   * \brief  Get the connection whose packets will be sent in this downstream frame. It implements the scheduling for downstream connections.
   * \return the connection to be served.   0: all connections have no data to send.
   * \param  amountToServe used to return the amount of data to be transmitted for this connection. must be 4-bytes aligned.
   */
  virtual const Ptr<Ngpon2ConnectionSender>  SelectConnToServe (uint32_t* amountToServe)=0;

  /**
   * \brief Adds a connection to the scheduler. The subclass may re-organize these connections in different ways for scheduling.
   * \param conn the downstream connection to be scheduled
   * \return void
   */
  virtual void  AddConnToScheduler (const Ptr<Ngpon2ConnectionSender>& conn)=0;

  /**
   * \brief prepare to start to generate one downstream frame
   */
  void Prepare2ProduceDsFrame ( );

  void SetChannelId (uint8_t channelId);

  uint8_t GetChannelId () const;




  //////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




protected:
  uint8_t m_channelId; // Channel ID
  Ptr<Ngpon2ConnectionSender> m_nullConn;  //used to return a null connection

  bool m_startFrame;  //whether it is the start of producing a downstream frame (to check the connection in segmentation mode)
 
  /* more variables may be needed */

private:

};

inline void 
Ngpon2OltDsScheduler::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2OltDsScheduler::GetChannelId () const
{
  return m_channelId;
}

}; // namespace ns3

#endif // NGPON2_OLT_DS_SCHEDULER_H
