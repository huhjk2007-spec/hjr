#ifndef	__HEADER_SHAMAN_ACTOR_SYSTEM__
#define	__HEADER_SHAMAN_ACTOR_SYSTEM__

#include <unordered_map>

class CHARACTER;

class CShamanActor //: public CHARACTER
{
	friend CHARACTER;

	public:

		CShamanActor(LPCHARACTER owner);
		virtual ~CShamanActor();

		LPCHARACTER GetOwner() const { return m_owner; }
		LPCHARACTER GetCharacter() const { return m_pkChar; }

		uint32_t GetVnum() const { return m_dwVnum; }

		uint32_t Summon(std::string shamanName, bool bSpawnFar = false);
		void Unsummon();
		
		void UseSkills();
		void UseSkill(BYTE dwVnum);
		int GetBuffValue(BYTE dwVnum) const;
		BYTE GetBuffLevel(BYTE dwVnum) const;
		void SetBuffLevel(BYTE dwVnum, BYTE byLevel);
		void UpgradeSkill(uint32_t dwVnum, LPITEM pkItem);
		bool TrainByQuest(BYTE dwVnum);
		bool IsTrainingSkill(uint32_t dwVnum) const;
		
		bool HasPremium() const;
		bool SetPremium(LPITEM pkItem);
		
		bool IsSummoned() const { return m_pkChar; }
		
		void UpdateInformations();
		void UpdateEquipment();
		
		virtual bool Update();

	protected:
		LPCHARACTER m_owner;
		uint32_t m_dwVnum;
		uint32_t m_dwLastActionTime;
		LPCHARACTER m_pkChar; // Instance of shaman(CHARACTER)
		uint32_t m_dwLastSkillTime;

		void OnDestroy() { m_pkChar = nullptr; }
		
		virtual bool UpdateFollowAI(); ///< ??? ????? AI ??
		virtual bool UpdatAloneActionAI(float fMinDist, float fMaxDist); ///< ?? ???? ?? ?? AI ??

		bool Follow(int32_t minDistance = 50) const;
};

class CShamanSystem
{
	friend EVENTFUNC(shamansystem_update_event);

	public:
		CShamanSystem(LPCHARACTER owner);
		~CShamanSystem();

		bool Update();

		CShamanActor* SummonItem(uint32_t itemId, bool bSpawnFar);

		void UnsummonItem(uint32_t itemId);
		bool TrainSkill(uint32_t dwSkillVnum, LPITEM pkItem);
		bool TrainByQuest(BYTE bySkillVnum);
		BYTE GetSkillLevel(BYTE bySkillVnum);
		
		bool UpgradePremium(LPITEM pkItem);
		void SendInformations();
		bool IsActiveShaman();
		void UpdateBuffEquipment();
		
	private:
		LPCHARACTER m_owner;
		std::unordered_map<uint32_t, std::unique_ptr<CShamanActor>> m_ShamanItemsMap;
		
		// Pet update
		uint32_t m_dwUpdatePeriod;
		uint32_t m_dwLastUpdateTime;
		LPEVENT m_pkShamanUpdateEvent;
};

#endif