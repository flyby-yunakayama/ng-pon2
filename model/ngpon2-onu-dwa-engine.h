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

#ifndef NGPON2_ONU_DWA_ENGINE_H
#define NGPON2_ONU_DWA_ENGINE_H

#include "ns3/object.h"

#include "ngpon2-onu-engine.h"

#include "ngpon2-channel.h"




namespace ns3{

/**
 * \ingroup ngpon2
 * \brief The class used to instantiate DWA functions of XG-PON at ONU side. 
 *
 */

class Ngpon2OnuDwaEngine : public Ngpon2OnuEngine
{
public:
  enum E_onuState { E_associated = 5, E_pending = 6, E_offSync = 7, E_profileLearning = 8, E_usTuning = 9, };

  /**
   * \brief Constructor
   */
  Ngpon2OnuDwaEngine ();
  virtual ~Ngpon2OnuDwaEngine ();

  /**
   * \brief  Set scheduled SFC, change state to Pending, and wait for scheduled SFC. 
   * \return void
   * \param  scheduled SFC. 
   * \param  target DS PON ID. 
   * \param  target US PON ID. 
   */
  void SetScheduledSfc (uint16_t scheduledSfc, uint32_t targetDsPonId, uint32_t targetUsPonId);

  /**
   * \brief  Start tuning to the target channel. 
   * \return void
   * \param  PON ID
   */
  void StartTuning (uint32_t ponId);

  /**
   * \brief  Change state to Off-sync. 
   * \return void
   */
  void TransitToOffSync ();

  /**
   * \brief  Change state to Profile-learning. 
   * \return void
   */
  void TransitToProfileLearning ();

  /**
   * \brief  Change state to US-tuning. 
   * \return void
   */
  void TransitToUsTuning ();

  /**
   * \brief  Finish tuning and change state to Associated. 
   * \return void
   */
  void FinishTuning ();

  /**
   * \brief  Generate the content of PLOAM message (Tuning_response) to have PLOAM engine generate it. 
   * \return void
   * \param  Operation code of Tuning_control message. (0x00: ACK, 0x03: Complete_u)
   */
  void SendTuningResponse (uint8_t operationCode);

  void SetEnabledChannel (const Ptr<Ngpon2Channel>& ch);

  const Ptr<Ngpon2Channel>& GetEnabledChannel ();

  void SetNumChannel (uint8_t numChannel);
  const uint8_t GetNumChannel ();

  E_onuState GetState ();
  void SetState (E_onuState state);

  uint16_t GetScheduledSfc ();

  uint32_t GetTargetDsPonId ();

  uint32_t GetTargetUsPonId ();




  //////////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




protected:




private:




protected:




private:
  uint8_t m_numChannel;
  Ptr<Ngpon2Channel> m_enabledChannel;
  E_onuState m_state;
  uint16_t m_scheduledSfc;
  uint32_t m_targetDsPonId;
  uint32_t m_targetUsPonId;
  uint32_t m_timeOffSync;
  uint32_t m_timeProfileLearning;
  uint32_t m_timeUsTuning;

};

///////////////////////////////////////////////////INLINE FUNCTIONS

inline void 
Ngpon2OnuDwaEngine::SetEnabledChannel (const Ptr<Ngpon2Channel>& ch)
{
  m_enabledChannel = ch;
}

inline const Ptr<Ngpon2Channel>& 
Ngpon2OnuDwaEngine::GetEnabledChannel ()
{
  NS_ASSERT_MSG((m_enabledChannel!=0), "Enabled channel has not been set yet.");
  return m_enabledChannel;
}

inline void 
Ngpon2OnuDwaEngine::SetNumChannel (uint8_t numChannel)
{
  m_numChannel = numChannel;
}

inline const uint8_t 
Ngpon2OnuDwaEngine::GetNumChannel ()
{
  return m_numChannel;
}

inline Ngpon2OnuDwaEngine::E_onuState 
Ngpon2OnuDwaEngine::GetState ()
{
  return m_state;
}
  
inline uint16_t 
Ngpon2OnuDwaEngine::GetScheduledSfc ()
{
  return m_scheduledSfc;
}

inline uint32_t 
Ngpon2OnuDwaEngine::GetTargetDsPonId ()
{
  return m_targetDsPonId;
}

inline uint32_t 
Ngpon2OnuDwaEngine::GetTargetUsPonId ()
{
  return m_targetUsPonId;
}




}; // namespace ns3
#endif /* NGPON2_ONU_DWA_ENGINE_H */
