/* -*-  Mode: C++; c-file-style: "gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2012 University College Cork (UCC), Ireland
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

#include "ngpon2-olt-dba-engine-round-robin.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltDbaEngineRoundRobin");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltDbaEngineRoundRobin);

TypeId 
Ngpon2OltDbaEngineRoundRobin::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltDbaEngineRoundRobin")
    .SetParent<Ngpon2OltDbaEngine> ()
    .AddConstructor<Ngpon2OltDbaEngineRoundRobin> ()
    .AddAttribute ("MaxPollingInterval", 
                   "The maximal interval to poll one T-CONT (Unit: nano-second).",
                   UintegerValue (Ngpon2OltDbaEngineRoundRobin::NGPON21_MAX_POLLING_INTERVAL),
                   MakeUintegerAccessor (&Ngpon2OltDbaEngineRoundRobin::m_maxPollingInterval),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("MaxServiceSize", 
                   "The maximal number of words that could be allocated to one T-CONT in a bandwidth allocation (Unit: word).",
                   UintegerValue (Ngpon2OltDbaEngineRoundRobin::NGPON21_TCONT_PER_SERVICE_MAX_SIZE),
                   MakeUintegerAccessor (&Ngpon2OltDbaEngineRoundRobin::m_maxServiceSize),
                   MakeUintegerChecker<uint32_t> ())
  ;
  return tid;
}
TypeId
Ngpon2OltDbaEngineRoundRobin::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}




Ngpon2OltDbaEngineRoundRobin::Ngpon2OltDbaEngineRoundRobin () : Ngpon2OltDbaEngine(),
  m_lastScheduledTcontIndex(0),
  m_getNextTcontAtBeginning(false)
{
  m_usAllTconts.clear();
}
Ngpon2OltDbaEngineRoundRobin::~Ngpon2OltDbaEngineRoundRobin ()
{
}










void 
Ngpon2OltDbaEngineRoundRobin::AddTcontToDbaEngine (const Ptr<Ngpon2TcontOlt>& tcont)
{
  NS_LOG_FUNCTION(this);

  m_usAllTconts.push_back(tcont);
  return;
} 



const Ptr<Ngpon2TcontOlt>& 
Ngpon2OltDbaEngineRoundRobin::GetNextTcontOlt ( )
{
  NS_LOG_FUNCTION(this);

//  uint32_t orgIndex = m_lastScheduledTcontIndex;

  m_lastScheduledTcontIndex++;
  if(m_lastScheduledTcontIndex >= m_usAllTconts.size()) m_lastScheduledTcontIndex = 0;

  return m_usAllTconts[m_lastScheduledTcontIndex];
}

const Ptr<Ngpon2TcontOlt>& 
Ngpon2OltDbaEngineRoundRobin::GetCurrentTcontOlt ( ) 
{
  NS_LOG_FUNCTION(this);

  return m_usAllTconts[m_lastScheduledTcontIndex];
}

const Ptr<Ngpon2TcontOlt>&
Ngpon2OltDbaEngineRoundRobin::GetFirstTcontOlt ( )
{
  NS_LOG_FUNCTION(this);

  Ptr<Ngpon2TcontOlt> tcontOlt = GetCurrentTcontOlt ( );
  if(m_getNextTcontAtBeginning == true) tcontOlt = GetNextTcontOlt ( );
  m_getNextTcontAtBeginning = true;
  NS_ASSERT_MSG((tcontOlt!=0), "There is no T-CONT in the network!!!");

  m_firstTcontOlt = tcontOlt;  //to break the following loop
  return m_firstTcontOlt;
}

bool
Ngpon2OltDbaEngineRoundRobin::CheckAllTcontsServed ( )
{
  NS_LOG_FUNCTION(this);
  if(m_firstTcontOlt == m_usAllTconts[m_lastScheduledTcontIndex])
  {
    /*******************************************************************
     * In this case, all T-CONTs are processed in the same BWmap.
     * Although the cursor has been moved at the last step, but the tcont isn't served.
     * For starting from the same t-cont in the next round,
     * one flag should be used to notify OLT that GetNextTcontOlt should not
     * be called at the beginning of the next round.
     *******************************************************************/
    m_getNextTcontAtBeginning = false;
    return true; //to break the DBA loop
  }
  else
    return false;
}


uint32_t 
Ngpon2OltDbaEngineRoundRobin::CalculateAmountData2Upload (const Ptr<Ngpon2TcontOlt>& tcontOlt,uint32_t allocatedSize, uint64_t nowNano)
{
  uint32_t size2Assign = tcontOlt->CalculateRemainingDataToServe(GetRtt(), GetFrameSlotSize()); 
  if(size2Assign > 0)
  {
    //always allow the t-cont to piggyback queue status report with its upstream data
    size2Assign += 1;      //one word for queue status report
    if(size2Assign > m_maxServiceSize) size2Assign = m_maxServiceSize;
    else if(size2Assign < 4) size2Assign  =4;    //smallest allocation for receiving data from ONU.
  }
  else
  {
    //whether to poll this t-cont for its queue status
    uint64_t lastPollingTime = tcontOlt->GetLatestPollingTime();
    if((nowNano - lastPollingTime) > m_maxPollingInterval) size2Assign = 1;
  }

  return size2Assign;
}



void 
Ngpon2OltDbaEngineRoundRobin::Prepare2ProduceBwmap ( )
{
}

void
Ngpon2OltDbaEngineRoundRobin::FinalizeBwmapProduction ( )
{
}


}//namespace ns3
