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
#include "ns3/uinteger.h"

#include "ngpon2-onu-us-scheduler-round-robin.h"
#include "ngpon2-onu-dwa-engine.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuUsSchedulerRoundRobin");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuUsSchedulerRoundRobin);

TypeId 
Ngpon2OnuUsSchedulerRoundRobin::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuUsSchedulerRoundRobin")
    .SetParent<Ngpon2OnuUsScheduler> ()
    .AddConstructor<Ngpon2OnuUsSchedulerRoundRobin> ()
    .AddAttribute ("MaxServiceSize", 
                   "The maximal number of bytes that could be allocated to one xgem-port in upstream burst (Unit: byte).",
                   UintegerValue (NGPON21_US_PER_SERVICE_MAX_SIZE),
                   MakeUintegerAccessor (&Ngpon2OnuUsSchedulerRoundRobin::m_maxServiceSize),
                   MakeUintegerChecker<uint32_t> ())
  ;
  return tid;
}
TypeId 
Ngpon2OnuUsSchedulerRoundRobin::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuUsSchedulerRoundRobin::Ngpon2OnuUsSchedulerRoundRobin() : Ngpon2OnuUsScheduler (),
  m_lastServedConnIndex(0)
{
}
Ngpon2OnuUsSchedulerRoundRobin::~Ngpon2OnuUsSchedulerRoundRobin ()
{
}

const Ptr<Ngpon2ConnectionSender> 
Ngpon2OnuUsSchedulerRoundRobin::SelectConnToServe (uint32_t* amountToServe, uint32_t payloadLength, uint32_t currentPayloadSize)
{
  NS_LOG_FUNCTION(this);

  NS_ASSERT_MSG((m_tcontOnu->GetConnNumber()>0), "There is no connection in this Alloc-ID!!!");
  NS_ASSERT_MSG(((m_lastServedConnIndex >= 0) && (m_lastServedConnIndex < m_tcontOnu->GetConnNumber())), "The index of the last served connection is strange!!!");

  const Ptr<Ngpon2OnuDwaEngine>& dwaEngine = GetDwaEngine ();

  const Ptr<Ngpon2ConnectionSender> lastConn = m_tcontOnu->GetConnByIndex(m_lastServedConnIndex);
  if(lastConn->IsSegmentationRunning()) 
  { //segmentation is running for the last connection served in the last burst
    *amountToServe = lastConn->GetFragBufOccupancy4Scheduling() * 4;
    return lastConn;
  }
  else
  {//get one connection that has data to send
    uint32_t num = m_tcontOnu->GetConnNumber();

    m_lastServedConnIndex++;
    if(m_lastServedConnIndex >= num) m_lastServedConnIndex = 0;
    uint16_t orgServedIndex = m_lastServedConnIndex;

    do
    {
      const Ptr<Ngpon2ConnectionSender> conn = m_tcontOnu->GetConnByIndex(m_lastServedConnIndex);
      uint32_t dataInQueue = conn->GetBufOccupancy4Scheduling() * 4;
      if(dataInQueue > 0)
      {
        if(dwaEngine->GetState () != Ngpon2OnuDwaEngine::E_pending || *amountToServe <= payloadLength - currentPayloadSize)
        {
          if(dataInQueue < m_maxServiceSize)  *amountToServe = dataInQueue;
          else *amountToServe = m_maxServiceSize;
          return conn;
        }
      }
      m_lastServedConnIndex++;
      if(m_lastServedConnIndex >= num) m_lastServedConnIndex = 0;
    } while(m_lastServedConnIndex != orgServedIndex);
  }

  return m_nullConn;
}

}; // namespace ns3

