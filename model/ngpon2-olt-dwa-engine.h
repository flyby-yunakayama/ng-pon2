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

#ifndef NGPON2_OLT_DWA_ENGINE_H
#define NGPON2_OLT_DWA_ENGINE_H

#include "ns3/object.h"

#include "ngpon2-olt-engine.h"

#include "ngpon2-tcont-olt.h"
#include "ngpon2-channel.h"


namespace ns3{

/**
 * \ingroup ngpon2
 * \brief The class used to instantiate DWA functions of NG-PON2 at OLT side. 
 *
 */

class Ngpon2OltDwaEngine : public Ngpon2OltEngine
{
public:
  enum E_oltState { E_unaware = 1, E_expecting = 2, E_hosting = 3, E_redirecting = 4, E_seeingOff = 5, }; // state definition

  /**
   * \brief Constructor
   */
  Ngpon2OltDwaEngine ();
  virtual ~Ngpon2OltDwaEngine ();

  /**
   * \brief  Register T-CONT to DWA engine. Insert map<alloc Id, T-CONT> and multimap<onu Id, alloc Id>. 
   * \return void
   * \param  Ngpon2TcontOlt
   */
  void AddTcontToDwaEngine (const Ptr<Ngpon2TcontOlt>& tcont);
  
  /**
   * \brief  Set the initial state of ONU. 
   * \return void
   * \param  ONU ID. 
   * \param  channel ID to enable. 
   */
  void SetInitialOnuState (uint16_t onuId, uint8_t chId);
  
  /**
   * \brief  Allocate initial channel to T-CONT, if the corresponding ONU is not assigned to any channel. 
   * \return Allocated channel Id. 
   * \param  Ngpon2TcontOlt to assign. 
   */
  virtual uint8_t AllocateInitialChannelToTcont (const Ptr<Ngpon2TcontOlt>& tcont)=0;
  
  /**
   * \brief  Check whether nor not to start the tuning procedure. 
   * \return bool: true->start tuning. 
   */
  virtual bool CheckTuningRequired ()=0;
  
  /**
   * \brief  Get ONU to handover to another channel in the tuning procedure. 
   * \return ONU ID. 
   */
  virtual uint16_t GetOnuToTune ()=0;
  
  /**
   * \brief  Get target channel in the tuning procedure. 
   * \return Target Ngpon2Channel. 
   */
  virtual const Ptr<Ngpon2Channel>& GetTargetChannel ()=0;
  
  /**
   * \brief  Calculate the Scheduled SFC. 
   * \return scheduled SFC. 
   * \param  ONU ID. 
   */
  virtual uint16_t CalculateScheduledSfc (uint16_t onuId)=0;
  
  /**
   * \brief  Call CheckTuningRequired recursively. 
   * \return void
   */
  void JudgeTuningPeriodically ();
  
  /**
   * \brief  Start the tuning procedure. Select ONU and target channel and start tuning. 
   * \return void
   */
  void GetReadyToTune ();
  
  /**
  * \brief  Start state transition and send Tuning_control (Request). 
   * \return void
   * \param  ONU ID. 
   * \param  target Ngpon2Channel. 
   */
  void StartTuningProcess (uint16_t onuId, const Ptr<Ngpon2Channel>& targetChannel);
  
  /**
   * \brief  Change the state of ONU to Seeing-off at source channel. 
   * \return void
   * \param  ONU ID. 
   */
  void TransitToSeeingOff (uint16_t onuId);
  
  /**
   * \brief  Finish tuning by sending Tuning_control(Complete_d). 
   * \return void
   * \param  ONU ID. 
   */
  void FinishTuning (uint16_t onuId);
  
  /**
   * \brief  Generate the content of PLOAM message (Tuning_control) to have PLOAM engine generate it. 
   * \return void
   * \param  ONU ID. 
   * \param  Operation code of Tuning_control message. (0x00:Request, 0x01:Complete_d). 
   */
  void SendTuningControl (uint16_t onuId, uint8_t operationCode);
  
  bool CheckOnuAssigned (uint16_t onuId);

  void SetEnabledChannel (uint16_t onuId, const Ptr<Ngpon2Channel>& ch);

  const Ptr<Ngpon2Channel>& GetEnabledChannel (uint16_t onuId);

  const Ptr<Ngpon2Channel>& GetEnabledChannel (const Ptr<Ngpon2TcontOlt>& tcont);

  std::vector<uint16_t> GetAllocFromOnu (uint16_t onuId);

  const Ptr<Ngpon2TcontOlt>& GetTcontFromAlloc (uint16_t allocId);

  void SetNumChannel (uint8_t numChannel);

  const uint8_t GetNumChannel ();

  E_oltState GetOnuState (uint16_t onuId, uint8_t channelId);

  void SetOnuState (uint16_t onuId, uint8_t channelId, E_oltState state);




  //////////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




protected:




private:




protected:
  std::map< uint16_t, Ptr<Ngpon2Channel> > m_enabledChannel; // Enabled channel for ONU (onuId, Ngpon2Channel)
  std::map< uint16_t, std::vector<E_oltState> > m_onuState; // State for each ONU
  std::map< uint16_t, uint8_t > m_srcChannelId; // src channel ID for tuning ONU
  std::map< uint16_t, uint8_t > m_targetChannelId; // target channel ID for tuning ONU

private:
  uint8_t m_numChannel;
  uint32_t m_tuningInterval;
  //std::vector< Ptr<Ngpon2TcontOlt> > m_usAllTconts; // T-CONT
  std::map< uint16_t, Ptr<Ngpon2TcontOlt> > m_allocIdTcont; // allocId, T-CONT
  std::multimap< uint16_t, uint16_t > m_idOnuAlloc; // onuId, allocId

};

///////////////////////////////////////////////////INLINE FUNCTIONS

inline bool 
Ngpon2OltDwaEngine::CheckOnuAssigned (uint16_t onuId)
{
  if(m_enabledChannel.count(onuId) == 1) {
    return true;
  } else {
    return false;
  }
}

inline void 
Ngpon2OltDwaEngine::SetEnabledChannel (uint16_t onuId, const Ptr<Ngpon2Channel>& ch)
{
  m_enabledChannel[onuId] = ch;
}

inline const Ptr<Ngpon2Channel>& 
Ngpon2OltDwaEngine::GetEnabledChannel (uint16_t onuId)
{
  NS_ASSERT_MSG((m_enabledChannel[onuId]!=0), "Enabled channel has not been set yet.");
  return m_enabledChannel[onuId];
}

inline const Ptr<Ngpon2Channel>& 
Ngpon2OltDwaEngine::GetEnabledChannel (const Ptr<Ngpon2TcontOlt>& tcont)
{
  uint16_t onuId = tcont->GetOnuId ();
  NS_ASSERT_MSG((m_enabledChannel[onuId]!=0), "Enabled channel has not been set yet.");
  return m_enabledChannel[onuId];
}

inline std::vector<uint16_t> 
Ngpon2OltDwaEngine::GetAllocFromOnu (uint16_t onuId)
{
  std::vector<uint16_t> allocId;
  allocId.clear();
  std::multimap< uint16_t, uint16_t >::iterator itr = m_idOnuAlloc.find(onuId);
  if(itr != m_idOnuAlloc.end()) {
    allocId.push_back(itr->second);
  }
  return allocId;
}

inline const Ptr<Ngpon2TcontOlt>& 
Ngpon2OltDwaEngine::GetTcontFromAlloc (uint16_t allocId)
{
  return m_allocIdTcont[allocId];
}

inline void 
Ngpon2OltDwaEngine::SetNumChannel (uint8_t numChannel)
{
  m_numChannel = numChannel;
}

inline const uint8_t 
Ngpon2OltDwaEngine::GetNumChannel ()
{
  return m_numChannel;
}

inline Ngpon2OltDwaEngine::E_oltState 
Ngpon2OltDwaEngine::GetOnuState (uint16_t onuId, uint8_t channelId)
{
  return m_onuState[onuId][channelId];
}




}; // namespace ns3
#endif /* NGPON2_OLT_DWA_ENGINE_H */
