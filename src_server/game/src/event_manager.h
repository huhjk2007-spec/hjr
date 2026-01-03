#pragma once
#include "../../common/tables.h"
#include <unordered_map>

class CEventManager : public singleton<CEventManager>
{
public:
	CEventManager();
	~CEventManager();

	enum EEventTypes
	{
		EVENT_TYPE_NONE,
		EVENT_TYPE_EXPERIENCE,
		EVENT_TYPE_ITEM_DROP,
		EVENT_TYPE_MINING,
		EVENT_TYPE_MOONLIGHT,
		EVENT_TYPE_HEXEGONAL_CHEST,
		EVENT_TYPE_FISHING,
#ifdef __MINI_GAME_RUMI__
		EVENT_TYPE_MINI_GAME_RUMI,
#endif
#ifdef ENABLE_FISH_EVENT
		EVENT_TYPE_FISH_EVENT,
#endif
#ifdef ENABLE_MINI_GAME_CATCH_KING
		EVENT_TYPE_MINI_GAME_CATCHKING,
#endif
#ifdef ENABLE_MINI_GAME_BNW
		EVENT_TYPE_MINI_GAME_BNW,
#endif
		EVENT_MAX_NUM
	};

	enum EEvent
	{
		CLEAR_ENTITY_STAGE1_ROUND = 1,
		CLEAR_ENTITY_STAGE2_ROUND = 6,

		DYNAMIC_CYCLE_STAGE1 = 5,
		DYNAMIC_CYCLE_STAGE2 = 10,

		STATIC_CYCLE_MAX_ROUND = 3,

		TANAKA_EVENT_MAP = 63,
		SIEGE_MAP_INDEX = 103,
		EVENT_MAP_INDEX = 230,

		EVENT_CHANNEL = 99,
	};

	enum EQueueType
	{
		QUEUE_TYPE_NONE,
		QUEUE_TYPE_START,
		QUEUE_TYPE_END,
	};

	void	Enqueue(BYTE bQueue, TEventTable* table);
	void	Dequeue(BYTE bQueue, TEventTable* table);
	void	CancelActiveEvents();

	void	Initialize(TEventTable* pTab, int iSize, bool bReload = false);
	void	UpdateEventStatus(DWORD dwID);

	int		GetEvent(const std::string strEventName);
	std::string		GetEventString(int iEvent);
	void	SendEventInfo(const LPCHARACTER ch, int iMonth);

	void	BuildEventNameMap();
	bool	GetEventState(int iEvent);
	void	SetEventState(TEventTable* table, bool bState);
	void	UpdateGameFlag(const char* c_szFlag, bool bState);

	void	SetReloadMode(bool bReload) { m_bReload = bReload; }
	bool	GetReloadMode() { return m_bReload; }

	bool	SetExperienceEvent(bool bActive, TEventTable* table);
	bool	SetItemDropEvent(bool bActive, TEventTable* table);
	bool	SetMiningEvent(bool bActive);
	bool	SetMoonlightEvent(bool bActive);
	bool	SetHexegonalEvent(bool bActive);
	bool	SetFishingEvent(bool bActive);
#ifdef __MINI_GAME_RUMI__
	bool	SetMiniGameRumiEvent(bool bActive, TEventTable* table);
#endif
#ifdef ENABLE_FISH_EVENT
	bool	SetFishEvent(bool bActive);
#endif
#ifdef ENABLE_MINI_GAME_CATCH_KING
	bool	SetMiniGameCatchKingEvent(bool bActive);
#endif
#ifdef ENABLE_MINI_GAME_BNW
	bool	SetMiniGameBNWEvent(bool bActive);
#endif

private:
	std::unordered_map<std::string, int> m_mapEventName;
	std::unordered_map<DWORD, TEventTable> m_mapEvent;

	typedef std::unordered_map<DWORD, LPEVENT> EventQueue;
	EventQueue m_mapEventStartQueue;
	EventQueue m_mapEventEndQueue;

	bool m_bReload;
};