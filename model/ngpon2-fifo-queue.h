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

#ifndef NGPON2_FIFO_QUEUE_H
#define NGPON2_FIFO_QUEUE_H

#include <queue>

#include "ngpon2-queue.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The FIFO queue used for each NG-PON2 connection at the sender side.
 *        Other queue disciplines may be implemented in the future.
 */
class Ngpon2FifoQueue : public Ngpon2Queue
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2FifoQueue ();
  virtual ~Ngpon2FifoQueue (); 

  ////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:

  virtual bool DoEnqueue (const Ptr<Packet>& p);
  virtual const Ptr<Packet> DoDequeue (void);     //note that we cannot return one reference since the queue might be empty.
  virtual const Ptr<const Packet> DoPeek (void) const;  //note that we cannot return one reference since the queue might be empty.

  std::queue<Ptr<Packet> > m_packets;

};

}; // namespace ns3

#endif // NGPON2_FIFO_QUEUE_H
