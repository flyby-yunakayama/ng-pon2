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
#include "ns3/log.h"

#include "ns3/enum.h"
#include "ns3/uinteger.h"
#include "ns3/ipv4-header.h"

#include "ngpon2-queue.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2Queue");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2Queue);


TypeId 
Ngpon2Queue::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2Queue")
    .SetParent<Object> ()
    .AddAttribute ("Mode", 
                   "Whether to use bytes (see MaxBytes) or packets (see MaxPackets) as the maximum queue size metric.",
                   EnumValue (NGPON2_QUEUE_MODE_BYTES),
                   MakeEnumAccessor (&Ngpon2Queue::SetMode),
                   MakeEnumChecker (NGPON2_QUEUE_MODE_BYTES, "NGPON2_QUEUE_MODE_BYTES",
                                    NGPON2_QUEUE_MODE_PACKETS, "NGPON2_QUEUE_MODE_PACKETS"))
    .AddAttribute ("MaxPackets", 
                   "The maximum number of packets that could be held by this FIFOQueue.",
                   UintegerValue (1000),      //1000 packets
                   MakeUintegerAccessor (&Ngpon2Queue::m_maxPackets),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("MaxBytes", 
                   "The maximum number of bytes that could be held by this FIFOQueue.",
                   UintegerValue (1000 * 1024),  //1Mbytes, close to 10Gbps * 1ms (rtt of a ngpon2).
                   MakeUintegerAccessor (&Ngpon2Queue::m_maxBytes),
                   MakeUintegerChecker<uint32_t> ())
    .AddTraceSource ("Enqueue", "Enqueue a packet in the queue.",
                     MakeTraceSourceAccessor (&Ngpon2Queue::m_traceEnqueue))
    .AddTraceSource ("Dequeue", "Dequeue a packet from the queue.",
                     MakeTraceSourceAccessor (&Ngpon2Queue::m_traceDequeue))
    .AddTraceSource ("Drop", "Drop a packet stored in the queue.",
                     MakeTraceSourceAccessor (&Ngpon2Queue::m_traceDrop))
  ;
  return tid;
}
TypeId
Ngpon2Queue::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2Queue::Ngpon2Queue() :
  m_nPackets (0),
  m_nBytes (0),
  m_nWords4Scheduling(0),
  m_remainingSegment (0),
  m_nTotalReceivedBytes (0),
  m_nTotalReceivedPackets (0),
  m_nTotalDroppedBytes (0),
  m_nTotalDroppedPackets (0)
{
  NS_LOG_FUNCTION_NOARGS ();
}
Ngpon2Queue::~Ngpon2Queue()
{
  NS_LOG_FUNCTION_NOARGS ();
}

bool 
Ngpon2Queue::Enqueue (const Ptr<Packet>& p)
{
  NS_LOG_FUNCTION (this << p);

  bool retval = DoEnqueue (p);
  if (retval)
    {
      NS_LOG_LOGIC ("m_traceEnqueue (p)");
      m_traceEnqueue (p);

      m_nPackets++;

      uint32_t size = p->GetSize ();
      m_nBytes += size;

      uint32_t sizeWord = CalculatePacketSize4Scheduling(size);
      m_nWords4Scheduling += sizeWord;

      m_nTotalReceivedBytes += size;
      m_nTotalReceivedPackets++;
    }
  return retval;
}

const Ptr<Packet>
Ngpon2Queue::Dequeue (void)
{
  NS_LOG_FUNCTION (this);

  const Ptr<Packet> packet = DoDequeue ();

  if (packet != 0)
    {
      NS_ASSERT (m_nBytes >= packet->GetSize ());
      NS_ASSERT (m_nPackets > 0);

      m_nPackets--;

      uint32_t size = packet->GetSize ();
      m_nBytes -= size;

      uint32_t sizeWord = CalculatePacketSize4Scheduling(size);
      m_nWords4Scheduling -= sizeWord;

      NS_LOG_LOGIC ("m_traceDequeue (packet)");
      m_traceDequeue (packet);
    }
  return packet;
}

void
Ngpon2Queue::Drop (const Ptr<Packet>& p)
{
  NS_LOG_FUNCTION (this << p);

  m_nTotalDroppedPackets++;
  m_nTotalDroppedBytes += p->GetSize ();

  NS_LOG_LOGIC ("m_traceDrop (p)");
  m_traceDrop (p);
}

void
Ngpon2Queue::PushFrontRemainingSegment (const Ptr<Packet>& pkt)
{
  NS_ASSERT_MSG((m_remainingSegment ==0), "Something is WRONG!!! Segments exist.");

  //We need not worry that the queue will be overflowed.
  //The segment to be pushed back is just one part of the packet just poped from this queue.
  m_remainingSegment = pkt;

  m_nPackets++;

  uint32_t size = pkt->GetSize ();
  m_nBytes += size;

  uint32_t sizeWord = CalculatePacketSize4Scheduling(size);
  m_nWords4Scheduling += sizeWord;

  return;
}




} // namespace ns3
