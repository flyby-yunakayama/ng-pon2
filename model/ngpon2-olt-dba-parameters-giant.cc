/*
 * Copyright (c)  2012 The Provost, Fellows and Scholars of the
 * College of the Holy and Undivided Trinity of Queen Elizabeth near Dublin.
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
 * Authors: Heather Crowley <crowleyh@tcd.ie>
 *          Yu Nakayama <yu.nakayama@neko9.org>
 */

#include "ngpon2-olt-dba-parameters-giant.h"
#include "ngpon2-olt-dba-engine-giant.h"

#include "ns3/log.h"

#include "ns3/enum.h"
#include "ns3/uinteger.h"
#include "ns3/double.h"

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltDbaParametersGiant);

TypeId
Ngpon2OltDbaParametersGiant::GetTypeId (void)
{
    static TypeId tid = TypeId ("ns3::Ngpon2OltDbaParametersGiant")
      .SetParent<Object> ()
      .AddConstructor<Ngpon2OltDbaParametersGiant> ()
      .AddAttribute ("ServiceIntervalTimer",
                     "Records maximum (in the case of fixed and assured bandwidth) or minimum "
                     "(non-assured bandwidth) interval between the consecutive intervals of a connection).",
                     UintegerValue (20000),
                     MakeUintegerAccessor (&Ngpon2OltDbaParametersGiant::m_serviceIntervalTimer),
                     MakeUintegerChecker<uint32_t> ())
      .AddAttribute ("ServiceInterval",
                     "The value to which the ServiceIntervalTimer is reset.",
                     UintegerValue (20000),
                     MakeUintegerAccessor (&Ngpon2OltDbaParametersGiant::m_serviceInterval),
                     MakeUintegerChecker<uint32_t> ())
      .AddAttribute ("AllocationBytes",
                     "The MINIMUM (in the case of fixed and assured) or MAXIMUM (non-assured) bandwidth"
                     "that can be assigned to an AllocId.",
                     UintegerValue (20000),
                     MakeUintegerAccessor (&Ngpon2OltDbaParametersGiant::m_allocationBytes),
                     MakeUintegerChecker<uint32_t> ())
      .AddAttribute ("BandwidthType",
                     "indicated whether it is fixed, assured, non-assured or best effort",
                      UintegerValue (0),
                      MakeUintegerAccessor (&Ngpon2OltDbaParametersGiant::m_bandwidthType),
                      MakeUintegerChecker<uint32_t> ())
      ;

    return tid;
  }

TypeId
Ngpon2OltDbaParametersGiant::GetInstanceTypeId (void) const
{
    return GetTypeId ();
}

Ngpon2OltDbaParametersGiant::Ngpon2OltDbaParametersGiant()
 :m_servedFlag(false)
{

}
Ngpon2OltDbaParametersGiant::~Ngpon2OltDbaParametersGiant()
{

}


Ngpon2OltDbaParametersGiant::Ngpon2OltDbaParametersGiant (uint32_t serviceRate, uint64_t serviceInterval, Ngpon2GiantBandwidthType bandwidthType)
:m_servedFlag(false)
{
  m_serviceInterval = serviceInterval;
  m_allocationBytes = serviceRate*serviceInterval;
  m_serviceIntervalTimer = serviceInterval;
  //TODO check if this is the correct initial value for timer?
  //should it start at 1 (fixed/assured), 0(non-assured), or start at service interval to count down?

  m_bandwidthType = bandwidthType;
}


//decrements the timer by 1
void
Ngpon2OltDbaParametersGiant:: UpdateTimer ()
{
  if (m_serviceIntervalTimer>Ngpon2OltDbaEngineGiant::TIMER_EXPIRE_VALUE)
    m_serviceIntervalTimer--;
}

//sets SImax timer timer to SImax (fixed or assured) and SImin timer to SImin (non assured)
void
Ngpon2OltDbaParametersGiant::ResetTimer ()
{
  m_serviceIntervalTimer = m_serviceInterval-1; //Timer counts from SiValue-1 to 0
}

uint32_t
Ngpon2OltDbaParametersGiant::GetAllocationBytes()
{
  return m_allocationBytes;
}

uint32_t
Ngpon2OltDbaParametersGiant::GetTimerValue()
{
  return m_serviceIntervalTimer;
}

uint64_t
Ngpon2OltDbaParametersGiant::GetServiceInterval()
{
  return m_serviceInterval;
}

Ngpon2GiantBandwidthType
Ngpon2OltDbaParametersGiant::GetBandwidthType()
{
  return m_bandwidthType;
}

void
Ngpon2OltDbaParametersGiant::SetAllocationBytes(uint32_t allocationBytes)
{
  m_allocationBytes = allocationBytes;
}

void
Ngpon2OltDbaParametersGiant::SetServiceInterval(uint64_t serviceInterval)
{
  m_serviceInterval = serviceInterval;
}

void
Ngpon2OltDbaParametersGiant::SetTimerValue(uint32_t timerValue)
{
  m_serviceIntervalTimer = timerValue;
}

void
Ngpon2OltDbaParametersGiant::SetBandwidthType(Ngpon2GiantBandwidthType bandwidthType)
{
  m_bandwidthType = bandwidthType;
}

}//end of namespace ns3
