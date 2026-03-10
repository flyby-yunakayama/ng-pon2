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

#ifndef NGPON2_QOS_PARAMETERS_H
#define NGPON2_QOS_PARAMETERS_H

#include "ns3/object.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The QoS parameters of a connection or tcont (aggregated from its connections), such as the minimum bandwidth, maximal service interval, etc.
 * TODO: change based on NG-PON2 standard, that is a little different with T-CONTs in G-PON.
 *
 */
class Ngpon2QosParameters : public Object
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2QosParameters ();
  virtual ~Ngpon2QosParameters ();

  enum Ngpon2TcontType
  {
    NGPON2_TCONT_TYPE_1 = 1,     /* TCONT 1 --- fixed bandwidth allocation: very important for upstream traffic, but unsuitable for downstream traffic. */
    NGPON2_TCONT_TYPE_2 = 2,     /* TCONT 2 --- assured bandwidth */
    NGPON2_TCONT_TYPE_3 = 3,     /* TCONT 3 --- assured + nonassured bandwidth */
    NGPON2_TCONT_TYPE_4 = 4,     /* TCONT 4 --- best effort service */
    NGPON2_TCONT_TYPE_5 = 5,     /* TCONT 5 --- general container with all kinds of bandwidth allocation */
  };

  ///////////////////////////////////////////////////////////////////////Deep Copy and Aggregation Operations
  /**
   * \brief aggregate the qosParameters (the parameter) into itself.
   *        Note that it is called by Ngpon2TcontOlt to produce Qos Parameters for the tcont based on its connections' qos parameters
   */
  void AggregateQosParameters(const Ptr<Ngpon2QosParameters>& qosParameters);

  /**
   * \brief deep copy the qosParameters (the parameter) into itself.
   */
  void DeepCopy(const Ptr<Ngpon2QosParameters>& qosParameters);

  /////////////////////////////////////////////Member variable accessors
  void SetTcontType (Ngpon2QosParameters::Ngpon2TcontType type);
  Ngpon2QosParameters::Ngpon2TcontType GetTcontType () const;

  void SetFixedBw (uint32_t bw);
  uint32_t GetFixedBw () const;

  void SetAssuredBw (uint32_t bw);
  uint32_t GetAssuredBw () const;

  void SetNonAssuredBw (uint32_t bw);
  uint32_t GetNonAssuredBw () const;

  void SetMaxBw (uint32_t bw);
  uint32_t GetMaxBw () const;

  void SetMaxInterval (uint32_t interval);
  uint32_t GetMaxInterval () const;




  /*
   * Added minInterval To Help with GIANT scheduler
   */
  void SetMinInterval (uint32_t interval);
  uint32_t GetMinInterval () const;




  //////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  Ngpon2TcontType m_tcontType; //the T-CONT type of this connection
  uint32_t  m_fixedBw;         //the fixed bandwidth. Unit: Bps (Byte per second), 32 bit integer is large enough for 10Gbps
  uint32_t  m_assuredBw;       //the assured bandwidth.
  uint32_t  m_nonAssuredBw;    //the non-assured bandwidth.
  uint32_t  m_maxBw;           //the maximal bandwidth.

  uint32_t  m_maxInterval;     //the maximal interval between consecutive service. Unit: nanosecond
  uint32_t  m_minInterval;     //the minimum interval between consecutive service. Unit: nanosecond

  /* more variables may be needed */

};




//////////////////////////////////////////////////INLINE Functions
inline void 
Ngpon2QosParameters::SetTcontType (Ngpon2QosParameters::Ngpon2TcontType type)
{
  m_tcontType = type;
}
inline Ngpon2QosParameters::Ngpon2TcontType 
Ngpon2QosParameters::GetTcontType () const
{
  return m_tcontType;
}

inline void 
Ngpon2QosParameters::SetFixedBw (uint32_t bw)
{
  m_fixedBw = bw;
}
inline uint32_t 
Ngpon2QosParameters::GetFixedBw () const
{
  return m_fixedBw;
}

inline void 
Ngpon2QosParameters::SetAssuredBw (uint32_t bw)
{
  m_assuredBw = bw;
}
inline uint32_t 
Ngpon2QosParameters::GetAssuredBw () const
{
  return m_assuredBw;
}

inline void 
Ngpon2QosParameters::SetNonAssuredBw (uint32_t bw)
{
  m_nonAssuredBw = bw;
}
inline uint32_t 
Ngpon2QosParameters::GetNonAssuredBw () const
{
  return m_nonAssuredBw;
}

inline void 
Ngpon2QosParameters::SetMaxBw (uint32_t bw)
{
  m_maxBw = bw;
}
inline uint32_t 
Ngpon2QosParameters::GetMaxBw () const
{
  return m_maxBw;
}

inline void 
Ngpon2QosParameters::SetMaxInterval (uint32_t interval)
{
  m_maxInterval = interval;
}
inline uint32_t 
Ngpon2QosParameters::GetMaxInterval () const
{
  return m_maxInterval;
}

/*
 * Added minInterval To Help with GIANT scheduler
 */
inline void
Ngpon2QosParameters::SetMinInterval (uint32_t interval)
{
  m_minInterval = interval;
}
inline uint32_t
Ngpon2QosParameters::GetMinInterval () const
{
  return m_minInterval;
}




}; // namespace ns3

#endif // NGPON2_QOS_PARAMETERS_H
