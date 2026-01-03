#pragma once

#ifdef ENABLE_WIKI
#include "../gamelib/ItemManager.h"
#include "../gamelib/ItemData.h"
#include "PythonNonPlayer.h"
#include "packet.h"
enum {
	MAX_REFINE_ITEM = 5,
	CUBE_MATERIAL_MAX = 6,
};

struct CubeData {
	int id;
	int rewardItem;
	int rewardCount;
	int gold;
	int gem;
	int mobIdx;
	std::vector<std::pair<int, int>> materials;
};

typedef struct r_table {
	DWORD id;
	DWORD item_vnums[MAX_REFINE_ITEM];
	DWORD item_count[MAX_REFINE_ITEM];
	DWORD cost;
	//DWORD src_num;
	//DWORD result_vnum;
	DWORD prob;
	DWORD refine_count;
} refineTable;

typedef struct refine_map {
	DWORD	itemVnum;
	DWORD	level;
	refine_map(DWORD _vnum, DWORD _level) :itemVnum(_vnum), level(_level) {}
} character_data;

typedef struct special_map {
	DWORD	itemVnum;
	DWORD	count;
	special_map(DWORD _vnum, DWORD _count):itemVnum(_vnum),count(_count){}
} special_data;


class CPythonWiki : public CSingleton <CPythonWiki>
{
public:

	CPythonWiki();
	virtual ~CPythonWiki();

	void	Destroy();

	bool	LoadItemTable(const char* c_szFileName);
	bool	LoadRefineTable(const char* c_szFileName);

	void	LoadItem(CItemData::TItemTable* item);
	void	LoadMonster(const char* c_szFileName);
	void	LoadChestInfo(const char* c_szFileName);
	void	LoadCubeData(const char* c_szFileName);
	int		GetCubeItemsSize(int npcVnum, int itemReward, int id);
	std::vector<int> FindNpcVnumsByItemReward(int itemReward);
	std::vector<CubeData>		GetCubeDataForNPC(int index);

	void	LoadShopData(const char* c_szFileName);
	int		GetShopSize();

	void	LoadCostumeData(const char* localeFile);
	void	ReadData(const char* localeFile);
	BYTE	GetRefineLevel(DWORD vnum, DWORD type, DWORD subtype);

	refineTable* GetRefineItem(DWORD index);
	bool	BlackList(DWORD vnum, DWORD type, DWORD subtype);

	bool	ReadSpecialDropItemFile(const char* c_pszFileName);
	bool	ReadMobDropItemFile(const char* c_pszFileName);

	void	ListReverse();

	std::unordered_map<DWORD, std::vector<special_data>> GetSpecialDrop() {return m_vecSpecialDrop;}
	std::unordered_map<DWORD, std::vector<special_data>> GetMobDrop() {return m_vecMobDrop;}

	std::vector<character_data> m_vecBossCategory[10];
	std::vector<character_data> m_vecMonsterCategory[10];
	std::vector<character_data> m_vecStoneCategory[10];
	std::vector<std::vector<character_data>> m_vecCategories[10];

	std::vector<character_data> m_vecWeapon[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecArmor[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecHelmets[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecShields[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecEarrings[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecBracelet[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecNecklace[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecShoes[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecBelt[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecTalisman[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecGlove[NRaceData::EJobs::JOB_MAX_NUM];
	std::vector<character_data> m_vecRings[NRaceData::EJobs::JOB_MAX_NUM];

	std::unordered_map<DWORD, std::vector<special_data>> m_vecSpecialDrop;
	std::unordered_map<DWORD, std::vector<special_data>> m_vecMobDrop;

protected:
	
	std::unordered_map<DWORD, refineTable*> m_vecRefineTable;
	// 4 character... [WARRIOR-ASSASSIN-SHAMAN-SURA]
	
	
};
#endif