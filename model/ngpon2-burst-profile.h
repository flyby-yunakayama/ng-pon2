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

#ifndef NGPON2_BURST_PROFILE_H
#define NGPON2_BURST_PROFILE_H

#include "ns3/object.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The burst profile (physical layer related information) that is used by ONU to transmit upstream bursts.
 */

class Ngpon2BurstProfile : public Object
{
public:

  static const uint8_t PSBU_PREAMBLE_DEFAULT_LEN = 20;   //unit:byte //160bits = 20bytes
	
  static const uint8_t PSBU_DELIMITER_DEFAULT_LEN = 4;   //unit:byte //32bits = 4bytes

  /**
   * \brief Constructor
   */
  Ngpon2BurstProfile ();
  virtual ~Ngpon2BurstProfile ();

  ///////////////////////////////////////////member variable accessors
  uint8_t GetPreambleLen ();
  void SetPreambleLen (uint8_t len);

  uint8_t GetDelimiterLen ();
  void SetDelimiterLen (uint8_t len);

  bool GetFec ();
  void SetFec (bool fecOrNot);

  //called by the helper to configure the same profile at both OLT and ONU.
  void DeepCopy(const Ptr<Ngpon2BurstProfile>& profile);

  ///////////////////////////////////////////required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  uint8_t  m_preambleLen;                //preamble length. unit: byte;
  uint8_t  m_delimiterLen;               //delimiter length. unit: byte
	bool     m_fec;                        //whether to enanle FEC. unit: byte
};




/////////////////////////////////////////////////////////INLINE Functions
inline uint8_t 
Ngpon2BurstProfile::GetPreambleLen ()
{
  return m_preambleLen;
}
inline void 
Ngpon2BurstProfile::SetPreambleLen (uint8_t len)
{
  m_preambleLen = len;
}

inline uint8_t 
Ngpon2BurstProfile::GetDelimiterLen ()
{
  return m_delimiterLen;
}
inline void 
Ngpon2BurstProfile::SetDelimiterLen (uint8_t len)
{
  m_delimiterLen = len;
}

inline bool 
Ngpon2BurstProfile::GetFec ()
{
  return m_fec;
}
inline void 
Ngpon2BurstProfile::SetFec (bool fecOrNot)
{
  m_fec = fecOrNot;
}




}; // namespace ns3

#endif // NGPON2_BURST_PROFILE_H
