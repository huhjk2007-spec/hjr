#include "StdAfx.h"

#if defined (ENABLE_WIKI)
#include "PythonWiki.h"
#include "PythonNetworkStream.h"
#include "PythonPlayer.h"
#include "../GameLib/ItemManager.h"
#include <map>
#include "../eterPack/EterPackManager.h"
#include "PythonWikiRenderTarget.h"
#include "PythonApplication.h"
#include "PythonNonPlayer.h"
#include <nlohmann/json.hpp>

bool printLocalDatainSysser = false;

CPythonWiki::~CPythonWiki(){Destroy();}
CPythonWiki::CPythonWiki(){Destroy();}

void CPythonWiki::Destroy()
{
	auto it = m_vecRefineTable.begin();
	while (it != m_vecRefineTable.end())
	{
		delete it->second;
		it = m_vecRefineTable.erase(it);
	}
	m_vecRefineTable.clear();
}


void CPythonWiki::ReadData(const char* localeFile)
{
	if (!LoadRefineTable("locale/common/refine_table.txt"))
		TraceError("CPythonApplication - CPythonWiki::LoadRefineTable(locale/common/refine_table.txt)");
	char szItemProto[256];
	snprintf(szItemProto, sizeof(szItemProto), "%s/item_proto", localeFile);
	if (!LoadItemTable(szItemProto))
		TraceError("CPythonWiki - LoadItemTable(%s) Error", szItemProto);
	ReadSpecialDropItemFile("locale/common/special_item_group.txt");
	ReadMobDropItemFile("locale/common/mob_drop_item.txt");
	LoadCostumeData("locale/common/costume_data.txt");
	LoadMonster("locale/common/mob_data.json");
	LoadChestInfo("locale/common/chest_data.json");
	LoadCubeData("locale/common/cube.txt");
	LoadShopData("locale/common/shopdata.txt");
}

std::vector<std::vector<CubeData>> m_CubeData;

void CPythonWiki::LoadCubeData(const char* c_szFileName)
{
	CMappedFile File;
	LPCVOID pData;
	if (!CEterPackManager::Instance().Get(File, c_szFileName, &pData))
		return;

	CMemoryTextFileLoader textFileLoader;
	textFileLoader.Bind(File.Size(), pData);

	CTokenVector TokenVector;
	CubeData currentCubeData;  // Temporary storage for a single cube data entry

	for (DWORD i = 0; i < textFileLoader.GetLineCount(); ++i)
	{
		if (textFileLoader.GetLineString(i)[0] == '#')
			continue;
		if (!textFileLoader.SplitLine(i, &TokenVector, "\t"))
			continue;

		if (TokenVector[0] == "section") {
			currentCubeData = CubeData();
		}
		else if (TokenVector[0] == "end") {
			int category = currentCubeData.mobIdx;  // Using mobIdx as a category identifier
			while (category >= m_CubeData.size()) {
				m_CubeData.push_back(std::vector<CubeData>());
			}
			m_CubeData[category].push_back(currentCubeData);
		}
		else if (TokenVector[0] == "npc") {
			currentCubeData.mobIdx = atoi(TokenVector[1].c_str());
		}
		else if (TokenVector[0] == "id") {
			currentCubeData.id = atoi(TokenVector[1].c_str());
		}
		else if (TokenVector[0] == "item") {
			int vnum = atoi(TokenVector[1].c_str());
			int count = atoi(TokenVector[2].c_str());
			currentCubeData.materials.push_back(std::make_pair(vnum, count));
		}
		else if (TokenVector[0] == "reward") {
			currentCubeData.rewardItem = atoi(TokenVector[1].c_str());
			currentCubeData.rewardCount = atoi(TokenVector[2].c_str());
		}
		else if (TokenVector[0] == "gold") {
			currentCubeData.gold = atoi(TokenVector[1].c_str());
		}
		else if (TokenVector[0] == "gem") {
			currentCubeData.gem = atoi(TokenVector[1].c_str());
		}
	}
}

int CPythonWiki::GetCubeItemsSize(int npcVnum, int itemReward, int id)
{
	int count = 0;

	for (const auto& categoryEntries : m_CubeData) {
		for (const CubeData& cubeEntry : categoryEntries) {
			if (cubeEntry.mobIdx == npcVnum && cubeEntry.rewardItem == itemReward && cubeEntry.id == id) {
				// Count the distinct items (materials) for this cube entry
				std::set<int> distinctItems;
				for (const auto& material : cubeEntry.materials) {
					distinctItems.insert(material.first);
				}
				count += distinctItems.size();
			}
		}
	}
	return count;
}

std::vector<int> CPythonWiki::FindNpcVnumsByItemReward(int itemReward)
{
	std::vector<int> npcVnums;

	for (const auto& categoryEntries : m_CubeData) {
		for (const CubeData& cubeEntry : categoryEntries) {
			if (cubeEntry.rewardItem == itemReward) {
				npcVnums.push_back(cubeEntry.mobIdx);
			}
		}
	}

	return npcVnums;
}

struct ShopEntry {
	int npcVnum;
	int itemVnum;
	int count;
};

std::map<int, std::vector<ShopEntry>> m_ShopData;
std::vector<std::set<int>> m_NpcVnumsByIndex; // New vector to store unique npcVnums by index
std::set<int> ShoppcVnums;
void CPythonWiki::LoadShopData(const char* c_szFileName)
{
	CMappedFile File;
	LPCVOID pData;
	if (!CEterPackManager::Instance().Get(File, c_szFileName, &pData))
		return;

	CMemoryTextFileLoader textFileLoader;
	textFileLoader.Bind(File.Size(), pData);

	CTokenVector TokenVector;

	for (DWORD i = 0; i < textFileLoader.GetLineCount(); ++i)
	{
		if (textFileLoader.GetLineString(i)[0] == '#')
			continue;
		if (!textFileLoader.SplitLine(i, &TokenVector, "\t"))
			continue;

		if (TokenVector.size() < 3)
			continue;

		int npcVnum = atoi(TokenVector[0].c_str());
		int itemVnum = atoi(TokenVector[1].c_str());
		int count = atoi(TokenVector[2].c_str());

		ShopEntry shopEntry;
		shopEntry.npcVnum = npcVnum;
		shopEntry.itemVnum = itemVnum;
		shopEntry.count = count;

		m_ShopData[npcVnum].push_back(shopEntry);

	}
}

int CPythonWiki::GetShopSize()
{
	std::set<int> npcVnums;
	for (size_t i = 0; i < m_ShopData.size(); ++i) {
		const auto& shopEntries = m_ShopData[i];
		for (size_t j = 0; j < shopEntries.size(); ++j) {
			const auto& shopEntry = shopEntries[j];
			npcVnums.insert(shopEntry.npcVnum);
		}
	}
	return npcVnums.size();
}

bool CPythonWiki::ReadSpecialDropItemFile(const char* c_pszFileName)
{
	CTextFileLoader loader;
	if (!loader.Load(c_pszFileName))
		return false;

	int iVnum;
	std::vector<special_data> vecSpecialData;
	std::string stName;
	TTokenVector* pTok;

	for (DWORD i = 0; i < loader.GetChildNodeCount(); ++i)
	{
		loader.SetChildNode(i);
		loader.GetCurrentNodeName(&stName);
		if (!loader.GetTokenInteger("vnum", &iVnum))
		{
			TraceError("ReadSpecialDropItemFile:Syntax error %s : no vnum, node %s", c_pszFileName, stName.c_str());
			loader.SetParentNode();
			continue;
		}
		vecSpecialData.clear();
		for (int k = 1; k < 256; ++k)
		{
			char buf[4];
			snprintf(buf, sizeof(buf), "%d", k);
			if (loader.GetTokenVector(buf, &pTok))
			{
				vecSpecialData.push_back(special_data(std::stoi(pTok->at(0)), std::stoi(pTok->at(1))));
				continue;
			}
			break;
		}

		if (vecSpecialData.size())
		{
			if (printLocalDatainSysser)
			{
				TraceError("                ");
				TraceError("ChestIndex: %d", iVnum);
				for (DWORD j = 0; j < vecSpecialData.size(); ++j)
					TraceError("Chest Data - Index: %d  ItemVnum: %d ItemCount: %d", j, vecSpecialData[j].itemVnum, vecSpecialData[j].count);
			}
			m_vecSpecialDrop.emplace(iVnum, vecSpecialData);
		}
		loader.SetParentNode();
	}
	return true;
}

bool CPythonWiki::ReadMobDropItemFile(const char* c_pszFileName)
{
	CTextFileLoader loader;
	if (!loader.Load(c_pszFileName))
		return false;

	int iVnum;
	std::vector<special_data> vecSpecialData;
	std::string stName;
	TTokenVector* pTok;
	
	for (DWORD i = 0; i < loader.GetChildNodeCount(); ++i)
	{
		loader.SetChildNode(i);
		loader.GetCurrentNodeName(&stName);
		if (!loader.GetTokenInteger("mob", &iVnum))
		{
			TraceError("ReadMobDropItemFile:Syntax error %s : no vnum, node %s", c_pszFileName, stName.c_str());
			loader.SetParentNode();
			continue;
		}
		vecSpecialData.clear();
		for (int k = 1; k < 256; ++k)
		{
			char buf[4];
			snprintf(buf, sizeof(buf), "%d", k);
			if (loader.GetTokenVector(buf, &pTok))
			{
				vecSpecialData.push_back(special_data(std::stoi(pTok->at(0)), std::stoi(pTok->at(1))));
				continue;
			}
			break;
		}
		if (vecSpecialData.size())
		{
			if (printLocalDatainSysser)
			{
				TraceError("                ");
				TraceError("MobIndex: %d", iVnum);
				for (DWORD j = 0; j < vecSpecialData.size(); ++j)
					TraceError("Mob Data - Index: %d  ItemVnum: %d ItemCount: %d", j, vecSpecialData[j].itemVnum, vecSpecialData[j].count);
			}
			m_vecMobDrop.emplace(iVnum, vecSpecialData);
		}
		loader.SetParentNode();
	}
	return true;
}

bool CompareLevel(character_data i, character_data j)
{
	return (i.level > j.level);
}

bool CompareLevelLow(character_data i, character_data j)
{
	return (i.level < j.level);
}
bool CPythonWiki::LoadItemTable(const char* c_szFileName)
{
	CMappedFile file;
	LPCVOID pvData;
	if (!CEterPackManager::Instance().Get(file, c_szFileName, &pvData))
		return false;
	DWORD dwFourCC, dwElements, dwDataSize, dwVersion = 0, dwStride = 0;
	DWORD s_adwItemProtoKey[4] =
	{
		173217,
		72619434,
		408587239,
		27973291
	};
	file.Read(&dwFourCC, sizeof(DWORD));
	if (dwFourCC == MAKEFOURCC('M', 'I', 'P', 'X'))
	{
		file.Read(&dwVersion, sizeof(DWORD));
		file.Read(&dwStride, sizeof(DWORD));
		if (dwVersion != 1)
		{
			TraceError("CPythonItem::LoadItemTable: invalid item_proto[%s] VERSION[%d]", c_szFileName, dwVersion);
			return false;
		}
		if (dwStride != sizeof(CItemData::TItemTable))
		{
			TraceError("CPythonItem::LoadItemTable: invalid item_proto[%s] STRIDE[%d] != sizeof(SItemTable)",c_szFileName, dwStride, sizeof(CItemData::TItemTable));
			return false;
		}
	}
	else if (dwFourCC != MAKEFOURCC('M', 'I', 'P', 'T'))
	{
		TraceError("CPythonItem::LoadItemTable: invalid item proto type %s", c_szFileName);
		return false;
	}
	file.Read(&dwElements, sizeof(DWORD));
	file.Read(&dwDataSize, sizeof(DWORD));
	BYTE* pbData = new BYTE[dwDataSize];
	file.Read(pbData, dwDataSize);
	CLZObject zObj;
	if (!CLZO::Instance().Decompress(zObj, pbData, s_adwItemProtoKey))
	{
		delete[] pbData;
		return false;
	}
	CItemData::TItemTable* table = (CItemData::TItemTable*)zObj.GetBuffer();
	for (DWORD i = 0; i < dwElements; ++i, ++table)
	{
		CPythonWiki::Instance().LoadItem(table);
	}
	delete[] pbData;

	for (DWORD j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; j++)
	{
		std::stable_sort(m_vecWeapon[j].begin(), m_vecWeapon[j].end(), CompareLevel);
		std::stable_sort(m_vecArmor[j].begin(), m_vecArmor[j].end(), CompareLevel);
		std::stable_sort(m_vecHelmets[j].begin(), m_vecHelmets[j].end(), CompareLevel);
		std::stable_sort(m_vecShields[j].begin(), m_vecShields[j].end(), CompareLevel);
		std::stable_sort(m_vecEarrings[j].begin(), m_vecEarrings[j].end(), CompareLevel);
		std::stable_sort(m_vecBracelet[j].begin(), m_vecBracelet[j].end(), CompareLevel);
		std::stable_sort(m_vecNecklace[j].begin(), m_vecNecklace[j].end(), CompareLevel);
		std::stable_sort(m_vecShoes[j].begin(), m_vecShoes[j].end(), CompareLevel);
		std::stable_sort(m_vecBelt[j].begin(), m_vecBelt[j].end(), CompareLevel);
		std::stable_sort(m_vecTalisman[j].begin(), m_vecTalisman[j].end(), CompareLevel);
		std::stable_sort(m_vecGlove[j].begin(), m_vecGlove[j].end(), CompareLevel);
		std::stable_sort(m_vecRings[j].begin(), m_vecRings[j].end(), CompareLevel);
	}
	return true;
}
bool CPythonWiki::BlackList(DWORD vnum, DWORD type, DWORD subtype)
{
	CMappedFile File;
	LPCVOID pData;
	if (!CEterPackManager::Instance().Get(File, "locale/common/item_blacklist.txt", &pData))
		return false;

	CMemoryTextFileLoader textFileLoader;
	textFileLoader.Bind(File.Size(), pData);

	CTokenVector TokenVector;

	std::vector<DWORD> blacklistedVnums;
	for (DWORD i = 0; i < textFileLoader.GetLineCount(); ++i)
	{
		if (textFileLoader.GetLineString(i)[0] == '#')
			continue;
		if (!textFileLoader.SplitLine(i, &TokenVector, "\t"))
			continue;

		if (TokenVector.size() < 1)
			continue;

		DWORD lineVnum;
		if (std::sscanf(TokenVector[0].c_str(), "%u", &lineVnum) != 1)
			continue;

		blacklistedVnums.push_back(lineVnum);
	}

	for (const DWORD& blacklistVnum : blacklistedVnums)
	{
		if (vnum == blacklistVnum)
			return false;
	}

	return true;
}

BYTE CPythonWiki::GetRefineLevel(DWORD vnum, DWORD type, DWORD subtype)
{
	if (type == CItemData::ITEM_TYPE_ARMOR && subtype == CItemData::ARMOR_PENDANT)
		return 200;

	return 9;
}

refineTable* CPythonWiki::GetRefineItem(DWORD index)
{
	const auto it = m_vecRefineTable.find(index);
	if (it != m_vecRefineTable.end())
	{
		return it->second;
	}
	return NULL;
}

bool CPythonWiki::LoadRefineTable(const char* c_szFileName)
{
	CMappedFile File;
	LPCVOID pData;
	if (!CEterPackManager::Instance().Get(File, c_szFileName, &pData))
		return false;

	CMemoryTextFileLoader textFileLoader;
	textFileLoader.Bind(File.Size(), pData);

	CTokenVector TokenVector;
	for (DWORD i = 0; i < textFileLoader.GetLineCount(); ++i)
	{
		if (textFileLoader.GetLineString(i)[0] == '#')
			continue;
		if (!textFileLoader.SplitLine(i, &TokenVector, "\t"))
			continue;
		if (TokenVector.size() != 15)
		{
			TraceError("CPythonWiki::LoadRefineTable(%s) - StrangeLine in %d\n", c_szFileName, i);
			continue;
		}
		refineTable* p = new refineTable;
		memset(p, 0, sizeof(refineTable));
		
		p->id = (DWORD)atoi(TokenVector[0].c_str());
		p->refine_count = 0;

		int row = 1;
		for (DWORD j = 0; j < MAX_REFINE_ITEM;++j)
		{
			p->item_vnums[j] = (DWORD)atoi(TokenVector[row].c_str());
		
			if (p->item_vnums[j] != 0){
				p->refine_count = j + 1;
			}
			

			row += 1;
			p->item_count[j] = (DWORD)atoi(TokenVector[row].c_str());
			row += 1;
		}

		p->cost = (DWORD)atoi(TokenVector[11].c_str());
		//p->src_num = (DWORD)atoi(TokenVector[12].c_str());
		//p->result_vnum = (DWORD)atoi(TokenVector[13].c_str());
		p->prob = (DWORD)atoi(TokenVector[14].c_str());
		m_vecRefineTable.insert(std::make_pair(p->id, p));
	}
	return true;
}

bool isFirstItem(DWORD itemVnum, const char* szname)
{
	std::string str = szname;
	//str += std::to_string(szname);
	if (str.find("+0") != std::string::npos)
		return true;
	return false;
}

bool isLastItem(DWORD itemVnum, const char* szname, BYTE itemType, BYTE itemSubtype)
{
	std::string str = szname;
	//str += std::to_string(itemVnum);

	DWORD maxRefine = CPythonWiki::Instance().GetRefineLevel(itemVnum, itemType, itemSubtype);
	std::string strrefine = "+";
	strrefine += std::to_string(maxRefine);
	//TraceError(" %s %s", str.c_str(), strrefine.c_str());
	if (str.find(strrefine.c_str()) != std::string::npos)
		return true;
	return false;
}

void CPythonWiki::ListReverse()
{
	for (DWORD j = 0; j < 3; j++)
	{
		std::stable_sort(m_vecStoneCategory[j].begin(), m_vecStoneCategory[j].end(), CompareLevelLow);
		std::stable_sort(m_vecBossCategory[j].begin(), m_vecBossCategory[j].end(), CompareLevelLow);
		std::stable_sort(m_vecMonsterCategory[j].begin(), m_vecMonsterCategory[j].end(), CompareLevelLow);
	}
}


std::map<BYTE, std::vector<DWORD>> m_CostumeData;

void CPythonWiki::LoadCostumeData(const char* c_szFileName)
{
	CMappedFile File;
	LPCVOID pData;
	if (!CEterPackManager::Instance().Get(File, c_szFileName, &pData))
		return;

	CMemoryTextFileLoader textFileLoader;
	textFileLoader.Bind(File.Size(), pData);

	CTokenVector TokenVector;
	for (DWORD i = 0; i < textFileLoader.GetLineCount(); ++i)
	{
		if (textFileLoader.GetLineString(i)[0] == '#')
			continue;
		if (!textFileLoader.SplitLine(i, &TokenVector, "\t"))
			continue;
		if (TokenVector.size() < 2)  // At least type and one value required
		{
			TraceError("CPythonWiki::LoadCostumeData(%s) - StrangeLine in %d\n", c_szFileName, i);
			continue;
		}

		BYTE type = static_cast<BYTE>(atoi(TokenVector[0].c_str()));

		if (TokenVector[1] == "range") {
			if (TokenVector.size() >= 4) {
				DWORD startRange = static_cast<DWORD>(atoi(TokenVector[2].c_str()));
				DWORD endRange = static_cast<DWORD>(atoi(TokenVector[3].c_str()));
				for (DWORD vnum = startRange; vnum <= endRange; ++vnum) {
					m_CostumeData[type].push_back(vnum);
				}
			}
		}
		else {
			for (size_t j = 1; j < TokenVector.size(); ++j)
			{
				DWORD vnum = static_cast<DWORD>(atoi(TokenVector[j].c_str()));
				m_CostumeData[type].push_back(vnum);
			}
		}
	}
}

using json = nlohmann::json;
std::map<uint8_t, std::vector<DWORD>> m_MonsterData;

void CPythonWiki::LoadMonster(const char* c_szFileName)
{
	CMappedFile File;
	LPCVOID pData;
	if (!CEterPackManager::Instance().Get(File, c_szFileName, &pData))
		return;

	std::string jsonStr(static_cast<const char*>(pData), File.Size());
	json monsterData = json::parse(jsonStr);

	for (const auto& groupEntry : monsterData.items())
	{
		const std::string& groupName = groupEntry.key();
		const json& groupData = groupEntry.value();

		uint8_t bIndex = groupData["id"];
		const json& vnums = groupData["vnums"];

		for (const auto& vnum : vnums)
		{
			DWORD mobVnum = vnum;
			m_MonsterData[bIndex].push_back(mobVnum);
		}
	}
}

std::map<BYTE, std::vector<DWORD>> m_ChestInfoData;
void CPythonWiki::LoadChestInfo(const char* c_szFileName)
{
	CMappedFile File;
	LPCVOID pData;
	if (!CEterPackManager::Instance().Get(File, c_szFileName, &pData))
		return;

	std::string jsonStr(static_cast<const char*>(pData), File.Size());
	json monsterData = json::parse(jsonStr);

    std::unordered_map<uint8_t, std::vector<DWORD>> vnumLists; // Temporary storage for vnum lists
	for (const auto& groupEntry : monsterData.items())
	{
		const std::string& groupName = groupEntry.key();
		const json& groupData = groupEntry.value();

		uint8_t bIndex = groupData["id"];
		const json& vnums = groupData["vnums"];
		for (const auto& vnum : vnums)
		{
			DWORD dwChestVnum = vnum;
			vnumLists[bIndex].push_back(dwChestVnum);
		}
	}

	// Populate the vectors after collecting all vnums
	for (const auto& vnumListEntry : vnumLists)
	{
		uint8_t bIndex = vnumListEntry.first;
		const std::vector<DWORD>& vnumList = vnumListEntry.second;

		for (const DWORD chestVnum : vnumList)
		{
			m_ChestInfoData[bIndex].emplace_back(chestVnum);
		}
	}
}

void CPythonWiki::LoadItem(CItemData::TItemTable* item)
{
	constexpr unsigned int flagList[NRaceData::EJobs::JOB_MAX_NUM] = {
		static_cast<unsigned int>(CItemData::ITEM_ANTIFLAG_WARRIOR),
		static_cast<unsigned int>(CItemData::ITEM_ANTIFLAG_ASSASSIN),
		static_cast<unsigned int>(CItemData::ITEM_ANTIFLAG_SHAMAN),
		static_cast<unsigned int>(CItemData::ITEM_ANTIFLAG_SURA),
		static_cast<unsigned int>(CItemData::ITEM_ANTIFLAG_WOLFMAN)
	};

	if (isLastItem(item->dwVnum, item->szLocaleName, item->bType, item->bSubType))
	{
		if (!BlackList(item->dwVnum, item->bType, item->bSubType))
			return;
		DWORD itemLevel = 0;
		for (DWORD j = 0; j < CItemData::ITEM_LIMIT_MAX_NUM; j++)
		{
			if (item->aLimits[j].bType == CItemData::LIMIT_LEVEL)
			{
				itemLevel = item->aLimits[j].lValue;
				break;
			}
		}

		if (item->bType == CItemData::ITEM_TYPE_WEAPON)
		{
			for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
			{
				if (!(item->dwAntiFlags & flagList[j]))
					m_vecWeapon[j].emplace_back(character_data(item->dwVnum, itemLevel));
			}
		}
		else if (item->bType == CItemData::ITEM_TYPE_ARMOR)
		{
			if (item->bSubType == CItemData::ARMOR_BODY)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
					{
						m_vecArmor[j].emplace_back(character_data(item->dwVnum, itemLevel));
					}
				}
			}
			else if (item->bSubType == CItemData::ARMOR_HEAD)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
						m_vecHelmets[j].emplace_back(character_data(item->dwVnum, itemLevel));
				}
			}
			else if (item->bSubType == CItemData::ARMOR_SHIELD)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
						m_vecShields[j].emplace_back(character_data(item->dwVnum, itemLevel));
				}
			}
			else if (item->bSubType == CItemData::ARMOR_WRIST)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
						m_vecBracelet[j].emplace_back(character_data(item->dwVnum, itemLevel));
				}
			}
			else if (item->bSubType == CItemData::ARMOR_FOOTS)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
						m_vecShoes[j].emplace_back(character_data(item->dwVnum, itemLevel));
				}
			}
			else if (item->bSubType == CItemData::ARMOR_NECK)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
						m_vecNecklace[j].emplace_back(character_data(item->dwVnum, itemLevel));
				}
			}
			else if (item->bSubType == CItemData::ARMOR_EAR)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
						m_vecEarrings[j].emplace_back(character_data(item->dwVnum, itemLevel));
				}
			}
			else if (item->bSubType == CItemData::ARMOR_PENDANT)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
						m_vecTalisman[j].emplace_back(character_data(item->dwVnum, itemLevel));
				}
			}
			else if (item->bSubType == CItemData::ARMOR_GLOVE)
			{
				for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
				{
					if (!(item->dwAntiFlags & flagList[j]))
						m_vecGlove[j].emplace_back(character_data(item->dwVnum, itemLevel));
				}
			}
			
		}
		else if (item->bType == CItemData::ITEM_TYPE_BELT)
		{
			for (BYTE j = 0; j < NRaceData::EJobs::JOB_MAX_NUM; ++j)
			{
				if (!(item->dwAntiFlags & flagList[j]))
					m_vecBelt[j].emplace_back(character_data(item->dwVnum, itemLevel));
			}
		}
	}
}

PyObject* wikiGetRefineItems(PyObject* poSelf, PyObject* poArgs)
{
	int iRefineIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iRefineIndex))
		return Py_BadArgument();
	const auto item = CPythonWiki::Instance().GetRefineItem(iRefineIndex);
	if (!item)
		return Py_BuildValue("i", 0);
	return Py_BuildValue("iiiiiiiiiiiiii", item->id,item->item_vnums[0], item->item_count[0],item->item_vnums[1], item->item_count[1],item->item_vnums[2], item->item_count[2],item->item_vnums[3], item->item_count[3],item->item_vnums[4], item->item_count[4],item->cost, item->prob, item->refine_count);
}

PyObject* wikiIsBlackList(PyObject* poSelf, PyObject* poArgs)
{
	int iItemVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &iItemVnum))
		return Py_BadArgument();
	int iType;
	if (!PyTuple_GetInteger(poArgs, 1, &iType))
		return Py_BadArgument();
	int iSubtype;
	if (!PyTuple_GetInteger(poArgs, 2, &iSubtype))
		return Py_BadArgument();
	return Py_BuildValue("i", CPythonWiki::Instance().BlackList(iItemVnum, iType, iSubtype));
}

PyObject* wikiGetCategorySize(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	int iCategoryType;
	if (!PyTuple_GetInteger(poArgs, 1, &iCategoryType))
		return Py_BadArgument();
	if (iType >= 0 && iType <= 3)
	{
		if (iCategoryType == 0)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecWeapon[iType].size());
		else if (iCategoryType == 1)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecArmor[iType].size());
		else if (iCategoryType == 2)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecHelmets[iType].size());
		else if (iCategoryType == 3)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecShields[iType].size());
		else if (iCategoryType == 4)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecEarrings[iType].size());
		else if (iCategoryType == 5)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecBracelet[iType].size());
		else if (iCategoryType == 6)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecNecklace[iType].size());
		else if (iCategoryType == 7)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecShoes[iType].size());
		else if (iCategoryType == 8)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecBelt[iType].size());
		else if (iCategoryType == 9)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecTalisman[iType].size());
		else if (iCategoryType == 10)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecGlove[iType].size());
		else if (iCategoryType == 11)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecRings[iType].size());
	}
	return Py_BuildValue("i", 0);
}

PyObject* wikiGetCategoryData(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	int iCategoryType;
	if (!PyTuple_GetInteger(poArgs, 1, &iCategoryType))
		return Py_BadArgument();
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 2, &iIndex))
		return Py_BadArgument();
	if (iType >= 0 && iType <= 3)
	{
		if (iCategoryType == 0)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecWeapon[iType][iIndex].itemVnum);
		else if (iCategoryType == 1)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecArmor[iType][iIndex].itemVnum);
		else if (iCategoryType == 2)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecHelmets[iType][iIndex].itemVnum);
		else if (iCategoryType == 3)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecShields[iType][iIndex].itemVnum);
		else if (iCategoryType == 4)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecEarrings[iType][iIndex].itemVnum);
		else if (iCategoryType == 5)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecBracelet[iType][iIndex].itemVnum);
		else if (iCategoryType == 6)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecNecklace[iType][iIndex].itemVnum);
		else if (iCategoryType == 7)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecShoes[iType][iIndex].itemVnum);
		else if (iCategoryType == 8)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecBelt[iType][iIndex].itemVnum);
		else if (iCategoryType == 9)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecTalisman[iType][iIndex].itemVnum);
		else if (iCategoryType == 10)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecGlove[iType][iIndex].itemVnum);
		else if (iCategoryType == 11)
			return Py_BuildValue("i", CPythonWiki::Instance().m_vecRings[iType][iIndex].itemVnum);
	}
	return Py_BuildValue("i", 0);
}

PyObject* wikiReadData(PyObject* poSelf, PyObject* poArgs)
{
	char* locale;
	if (!PyTuple_GetString(poArgs, 0, &locale))
		return Py_BuildException();
	CPythonWiki::Instance().ReadData(locale);
	return Py_BuildNone();
}

PyObject* wikiGetRefineMaxLevel(PyObject* poSelf, PyObject* poArgs)
{
	int iItemVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &iItemVnum))
		return Py_BuildException();
	CItemManager::Instance().SelectItemData(iItemVnum);
	CItemData* pItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pItemData)
		return Py_BuildValue("i", CPythonWiki::Instance().GetRefineLevel(iItemVnum, 0, 0));
	return Py_BuildValue("i", CPythonWiki::Instance().GetRefineLevel(iItemVnum, pItemData->GetType(), pItemData->GetSubType()));
}

PyObject* wikiGetChestSize(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BuildException();

	const auto it = m_ChestInfoData.find(iType);
	if (it != m_ChestInfoData.end())
		return Py_BuildValue("i", it->second.size());
	return Py_BuildValue("i", 0);
}

PyObject* wikiGetChestData(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BuildException();
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iIndex))
		return Py_BuildException();
	const auto it = m_ChestInfoData.find(iType);
	if (it != m_ChestInfoData.end())
		return Py_BuildValue("i", it->second[iIndex]);
	return Py_BuildValue("ii", 0,0);
}

PyObject* wikiGetSpecialInfoSize(PyObject* poSelf, PyObject* poArgs)
{
	int iItemVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &iItemVnum))
		return Py_BuildException();
	const auto it = CPythonWiki::Instance().m_vecSpecialDrop.find(iItemVnum);
	if (it != CPythonWiki::Instance().m_vecSpecialDrop.end())
		return Py_BuildValue("i", it->second.size());
	return Py_BuildValue("i", 0);
}

PyObject* wikiGetSpecialInfoData(PyObject* poSelf, PyObject* poArgs)
{
	int iItemVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &iItemVnum))
		return Py_BuildException();
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iIndex))
		return Py_BuildException();
	const auto it = CPythonWiki::Instance().m_vecSpecialDrop.find(iItemVnum);
	if (it != CPythonWiki::Instance().m_vecSpecialDrop.end())
		return Py_BuildValue("ii", it->second[iIndex].itemVnum, it->second[iIndex].count);
	return Py_BuildValue("ii", 0, 0);
}

PyObject* wikiGetMobInfoSize(PyObject* poSelf, PyObject* poArgs)
{
	int iItemVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &iItemVnum))
		return Py_BuildException();
	const auto it = CPythonWiki::Instance().m_vecMobDrop.find(iItemVnum);
	if (it != CPythonWiki::Instance().m_vecMobDrop.end())
		return Py_BuildValue("i", it->second.size());
	return Py_BuildValue("i", 0);
}

PyObject* wikiGetMobInfoData(PyObject* poSelf, PyObject* poArgs)
{
	int iItemVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &iItemVnum))
		return Py_BuildException();
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iIndex))
		return Py_BuildException();
	const auto it = CPythonWiki::Instance().m_vecMobDrop.find(iItemVnum);
	if (it == CPythonWiki::Instance().m_vecMobDrop.end())
		return Py_BuildValue("ii",0,0);
	return Py_BuildValue("ii", it->second[iIndex].itemVnum, it->second[iIndex].count);
}

PyObject* wikiGetBossSize(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	return Py_BuildValue("i", CPythonWiki::Instance().m_vecBossCategory[iType].size());
}

PyObject* wikiGetBossData(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iIndex))
		return Py_BadArgument();
	return Py_BuildValue("i", CPythonWiki::Instance().m_vecBossCategory[iType][iIndex]);
}

PyObject* wikiCostumeSize(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	const auto it = m_CostumeData.find(iType);
	if (it != m_CostumeData.end())
		return Py_BuildValue("i", it->second.size());
	return Py_BuildValue("i", 0);
}
PyObject* wikiCostumeData(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iIndex))
		return Py_BadArgument();
	const auto it = m_CostumeData.find(iType);
	if (it != m_CostumeData.end())
		return Py_BuildValue("i", it->second[iIndex]);
	return Py_BuildValue("i", 0);
}

PyObject* wikiGetMonsterSize(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	return Py_BuildValue("i", CPythonWiki::Instance().m_vecMonsterCategory[iType].size());
}

PyObject* wikiGetMonsterData(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iIndex))
		return Py_BadArgument();
	return Py_BuildValue("i", CPythonWiki::Instance().m_vecMonsterCategory[iType][iIndex]);
}

PyObject* wikiGetMobSize(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	const auto it = m_MonsterData.find(iType);
	if (it != m_MonsterData.end())
	{
		TraceError("Type : %d | Size : %d", iType, it->second.size());
		return Py_BuildValue("i", it->second.size());
	}
	return Py_BuildValue("i", 0);
}

PyObject* wikiGetMobData(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iIndex))
		return Py_BadArgument();
	const auto it = m_MonsterData.find(iType);
	if (it != m_MonsterData.end())
		return Py_BuildValue("i", it->second[iIndex]);
	return Py_BuildValue("i", 0);
}

PyObject* wikiGetItemDropFromChest(PyObject* poSelf, PyObject* poArgs)
{
	int szItemVnum = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &szItemVnum))
		return Py_BadArgument();
	bool szIsRefineItem = false;
	if (!PyTuple_GetBoolean(poArgs, 1, &szIsRefineItem))
		return Py_BadArgument();

	PyObject* poList = PyList_New(0);

	const BYTE refineLevel = szIsRefineItem ? CPythonWiki::Instance().GetRefineLevel(szItemVnum, 0, 0) : 0;
	const auto m_vec_ItemRange = CPythonWiki::Instance().GetSpecialDrop();

	for (const auto& [chestVnum, chestData] : m_vec_ItemRange)
	{
		if (chestData.size() > 0)
		{
			if (szIsRefineItem)
			{
				for (const auto& dataItem : chestData)
				{
					if (szItemVnum >= dataItem.itemVnum && szItemVnum <= dataItem.itemVnum + refineLevel)
					{
						const auto obj = Py_BuildValue("i", chestVnum);
						PyList_Append(poList, obj);
#ifdef ENABLE_LEAK_FIX
						fix_leak.push_back(obj);
#endif
						break;
					}
				}
			}
			else
			{
				for (const auto& dataItem : chestData)
				{
					if (szItemVnum == dataItem.itemVnum)
					{
						const auto obj = Py_BuildValue("i", chestVnum);
						PyList_Append(poList, obj);
#ifdef ENABLE_LEAK_FIX
						fix_leak.push_back(obj);
#endif
						break;
					}

				}
			}

		}
	}
#ifdef ENABLE_LEAK_FIX
	fix_leak.push_back(poList);
#endif
	return Py_BuildValue("O", poList);
}

PyObject* wikiGetItemDropFromMonster(PyObject* poSelf, PyObject* poArgs)
{
	int szItemVnum = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &szItemVnum))
		return Py_BadArgument();
	bool szIsRefineItem = false;
	if (!PyTuple_GetBoolean(poArgs, 1, &szIsRefineItem))
		return Py_BadArgument();

	PyObject* poList = PyList_New(0);
	const BYTE refineLevel = szIsRefineItem ? CPythonWiki::Instance().GetRefineLevel(szItemVnum, 0, 0) : 0;
	const auto m_vec_ItemRange = CPythonWiki::Instance().GetMobDrop();
	for (const auto& [mobVnum, mobData] : m_vec_ItemRange)
	{
		if (mobData.size() > 0)
		{
			if (szIsRefineItem)
			{
				for (const auto& dataItem : mobData)
				{
					if (szItemVnum >= dataItem.itemVnum && szItemVnum <= dataItem.itemVnum + refineLevel)
					{
						const auto obj = Py_BuildValue("i", mobVnum);
						PyList_Append(poList, obj);
#ifdef ENABLE_LEAK_FIX
						fix_leak.push_back(obj);
#endif

						break;
					}
				}
			}
			else
			{
				for (const auto& dataItem : mobData)
				{
					if (szItemVnum == dataItem.itemVnum)
					{
						const auto obj = Py_BuildValue("i", mobVnum);
						PyList_Append(poList, obj);
#ifdef ENABLE_LEAK_FIX
						fix_leak.push_back(obj);
#endif
						break;
					}

				}
			}
		}
	}
#ifdef ENABLE_LEAK_FIX
	fix_leak.push_back(poList);
#endif
	return Py_BuildValue("O", poList);
}

PyObject* wikiRegisterModelViewWindow(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int hwnd;
	if (!PyTuple_GetInteger(poArgs, 1, &hwnd))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().RegisterRenderModule(moduleID, hwnd);
	return Py_BuildNone();
}

PyObject* wikiGetFreeModelViewID(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonWikiRenderTarget::instance().GetFreeID());
}

PyObject* wikiManageModelViewVisibility(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	bool flag = false;
	if (!PyTuple_GetBoolean(poArgs, 1, &flag))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().ManageModelViewVisibility(moduleID, flag);
	return Py_BuildNone();
}

PyObject* wikiShowModelViewManager(PyObject* poSelf, PyObject* poArgs)
{
	bool flag = false;
	if (!PyTuple_GetBoolean(poArgs, 0, &flag))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().ShowModelViewManager(flag);
	return Py_BuildNone();
}

PyObject* wikiSetModelViewModel(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int moduleVnum;
	if (!PyTuple_GetInteger(poArgs, 1, &moduleVnum))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetModelViewModel(moduleID, moduleVnum);
	return Py_BuildNone();
}

PyObject* wikiSetWeaponModel(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int weaponVnum;
	if (!PyTuple_GetInteger(poArgs, 1, &weaponVnum))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetWeaponModel(moduleID, weaponVnum);
	return Py_BuildNone();
}

#ifdef ENABLE_AURA_COSTUME_SYSTEM
PyObject* wikiSetAuraModel(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int auraVnum;
	if (!PyTuple_GetInteger(poArgs, 1, &auraVnum))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetAuraModel(moduleID, auraVnum);
	return Py_BuildNone();
}
#endif

#ifdef ENABLE_ACCE_COSTUME_SYSTEM
PyObject* wikiSetAcceModel(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int sashVnum;
	if (!PyTuple_GetInteger(poArgs, 1, &sashVnum))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetAcceModel(moduleID, sashVnum);
	return Py_BuildNone();
}
#endif

#ifdef ENABLE_EFFECT_SYSTEM
PyObject* wikiSetArmorEffectModel(PyObject* poSelf, PyObject* poArgs)
{
	BYTE moduleID = 0;
	if (!PyTuple_GetByte(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int iArmorEffect = 0;
	if (!PyTuple_GetInteger(poArgs, 1, &iArmorEffect))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetArmorEffect(moduleID, iArmorEffect);
	return Py_BuildNone();
}

PyObject* wikiSetWeaponEffectModel(PyObject* poSelf, PyObject* poArgs)
{
	BYTE moduleID = 0;
	if (!PyTuple_GetByte(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int iWeaponEffect = 0;
	if (!PyTuple_GetInteger(poArgs, 1, &iWeaponEffect))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetWeaponEffect(moduleID, iWeaponEffect);
	return Py_BuildNone();
}
#endif

PyObject* wikiSetScale(PyObject* poSelf, PyObject* poArgs)
{
	BYTE moduleID = 0;
	if (!PyTuple_GetByte(poArgs, 0, &moduleID))
		return Py_BadArgument();

	float xScale;
	if (!PyTuple_GetFloat(poArgs, 1, &xScale))
		return Py_BadArgument();
	float yScale;
	if (!PyTuple_GetFloat(poArgs, 2, &yScale))
		return Py_BadArgument();
	float zScale;
	if (!PyTuple_GetFloat(poArgs, 3, &zScale))
		return Py_BadArgument();

	CPythonWikiRenderTarget::Instance().SetScale(moduleID, zScale, yScale, xScale);
	return Py_BuildNone();
}


PyObject* wikiSetModelForm(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int mainVnum;
	if (!PyTuple_GetInteger(poArgs, 1, &mainVnum))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetModelForm(moduleID, mainVnum);
	return Py_BuildNone();
}

PyObject* wikiSetModelHair(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	int hairVnum;
	if (!PyTuple_GetInteger(poArgs, 1, &hairVnum))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetModelHair(moduleID, hairVnum);
	return Py_BuildNone();
}

PyObject* wikiSetModelV3Eye(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	float x, y, z;
	if (!PyTuple_GetFloat(poArgs, 1, &x))
		return Py_BadArgument();

	if (!PyTuple_GetFloat(poArgs, 2, &y))
		return Py_BadArgument();

	if (!PyTuple_GetFloat(poArgs, 3, &z))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetModelV3Eye(moduleID, x, y, z);
	return Py_BuildNone();
}

PyObject* wikiSetModelV3Target(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	float x, y, z;
	if (!PyTuple_GetFloat(poArgs, 1, &x))
		return Py_BadArgument();

	if (!PyTuple_GetFloat(poArgs, 2, &y))
		return Py_BadArgument();

	if (!PyTuple_GetFloat(poArgs, 3, &z))
		return Py_BadArgument();

	CPythonWikiRenderTarget::instance().SetModelV3Target(moduleID, x, y, z);
	return Py_BuildNone();
}

PyObject* renderTargetSetWikiBackground(PyObject* poSelf, PyObject* poArgs)
{
	int moduleID;
	if (!PyTuple_GetInteger(poArgs, 0, &moduleID))
		return Py_BadArgument();

	CPythonWikiRenderTarget::Instance().CreateWikiBackground(
		moduleID, CPythonApplication::Instance().GetWidth(),
		CPythonApplication::Instance().GetHeight());

	return Py_BuildNone();
}

// Inside your CPythonWiki class definition

PyObject* wikiCubeSize(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();
	return Py_BuildValue("i", m_CubeData[iType].size());
}

PyObject* wikiGetCubeNpcVnum(PyObject* poSelf, PyObject* poArgs)
{
	int itemReward;
	if (!PyTuple_GetInteger(poArgs, 0, &itemReward))
		return Py_BadArgument();

	std::vector<int> npcVnums = CPythonWiki::Instance().FindNpcVnumsByItemReward(itemReward);

	PyObject* pyNpcVnums = PyList_New(npcVnums.size());
	for (size_t i = 0; i < npcVnums.size(); ++i) {
		PyList_SetItem(pyNpcVnums, i, Py_BuildValue("i", npcVnums[i]));
	}

	return pyNpcVnums;
}

PyObject* wikiGetCubeData(PyObject* poSelf, PyObject* poArgs)
{
	int index;
	int listIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &index) || !PyTuple_GetInteger(poArgs, 1, &listIndex))
		return Py_BadArgument();

	const auto& cubeData = m_CubeData[index][listIndex]; // Assuming you have a data structure to store cube data

	// Construct a tuple or list to hold the cube data
	PyObject* pyCubeData = Py_BuildValue("(iiii)", cubeData.mobIdx, cubeData.rewardItem, cubeData.id);

	// Assuming you have a data structure to store materialList
	PyObject* pyMaterialDataList = PyList_New(CUBE_MATERIAL_MAX);
	for (int j = 0; j < CUBE_MATERIAL_MAX; ++j) {
		const auto& material = cubeData.materials[j];
		PyObject* pyMaterial = Py_BuildValue("(ii)", material.first, material.second);
		PyList_SetItem(pyMaterialDataList, j, pyMaterial);
	}

	// Add the material data list to the cube data tuple
	PyTuple_SetItem(pyCubeData, 3, pyMaterialDataList);

	return pyCubeData;
}

PyObject* wikiGetCubeCostdata(PyObject* poSelf, PyObject* poArgs)
{
	int mobVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &mobVnum))
		return Py_BadArgument();
	int itemReward;
	if (!PyTuple_GetInteger(poArgs, 1, &itemReward))
		return Py_BadArgument();
	int id;
	if (!PyTuple_GetInteger(poArgs, 2, &id))
		return Py_BadArgument();

	for (const auto& categoryEntries : m_CubeData) {
		for (const CubeData& cubeEntry : categoryEntries) {
			if (cubeEntry.mobIdx == mobVnum && cubeEntry.rewardItem == itemReward && cubeEntry.id == id) {
				return Py_BuildValue("ii", cubeEntry.gold, cubeEntry.gem);
			}
		}
	}
	return Py_BuildValue("i", 0);  // Entry not found or out of bounds
}

PyObject* wikiGetCubeItemsSize(PyObject* poSelf, PyObject* poArgs)
{
	int mobVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &mobVnum))
		return Py_BadArgument();
	int itemReward;
	if (!PyTuple_GetInteger(poArgs, 1, &itemReward))
		return Py_BadArgument();
	int id;
	if (!PyTuple_GetInteger(poArgs, 2, &id))
		return Py_BadArgument();
	return Py_BuildValue("i", CPythonWiki::Instance().GetCubeItemsSize(mobVnum, itemReward, id)); 
}

PyObject* wikiGetShopSize(PyObject* poSelf, PyObject* poArgs)
{
	int npcVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &npcVnum))
		return Py_BadArgument();

	const auto& shopEntries = m_ShopData[npcVnum];
	int size = static_cast<int>(shopEntries.size());
	return Py_BuildValue("i", size);
}

PyObject* wikiGetShopNpcSize(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonWiki::Instance().GetShopSize());
}

PyObject* wikiGetShopItemVnums(PyObject* poSelf, PyObject* poArgs)
{
	int npcVnum, index;
	if (!PyTuple_GetInteger(poArgs, 0, &npcVnum) || !PyTuple_GetInteger(poArgs, 1, &index))
		return Py_BadArgument();

	const auto& shopEntries = m_ShopData[npcVnum];
	if (index >= 0 && index < shopEntries.size()) {
		int itemVnum = shopEntries[index].itemVnum;
		int itemCount = shopEntries[index].count;
		return Py_BuildValue("ii", itemVnum, itemCount);
	}

	return Py_BuildValue("i", 0); // Return 0 if index is out of range
}

PyObject* wikiGetShopNpcVnum(PyObject* poSelf, PyObject* poArgs)
{
	int itemVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &itemVnum))
		return Py_BadArgument();

	std::set<int> npcVnums;

	for (const auto& shopEntries : m_ShopData)
	{
		for (const ShopEntry& shopEntry : shopEntries.second)
		{
			if (shopEntry.itemVnum == itemVnum)
			{
				npcVnums.insert(shopEntry.npcVnum);
			}
		}
	}

	PyObject* pyNpcVnums = PyList_New(npcVnums.size());
	int index = 0;
	for (int npcVnum : npcVnums)
	{
		PyObject* pyNpcVnum = Py_BuildValue("i", npcVnum);
		PyList_SetItem(pyNpcVnums, index++, pyNpcVnum);
	}

	return pyNpcVnums;
}




void initWiki()
{
	static PyMethodDef s_methods[] =
	{
		{ "GetRefineItems",	wikiGetRefineItems,	METH_VARARGS },
		{ "IsBlackList",	wikiIsBlackList,	METH_VARARGS },

		{ "GetCategorySize",	wikiGetCategorySize,	METH_VARARGS },
		{ "GetCategoryData",	wikiGetCategoryData,	METH_VARARGS },

		{ "GetBossSize",	wikiGetBossSize,	METH_VARARGS },
		{ "GetBossData",	wikiGetBossData,	METH_VARARGS },

		{ "GetMonsterSize",	wikiGetMonsterSize,	METH_VARARGS },
		{ "GetMonsterData",	wikiGetMonsterData,	METH_VARARGS },

		{ "GetCostumeSize",	wikiCostumeSize,	METH_VARARGS },
		{ "GetCostumeData",	wikiCostumeData,	METH_VARARGS },

		{ "GetMobSize",	wikiGetMobSize,	METH_VARARGS },
		{ "GetMobData",	wikiGetMobData,	METH_VARARGS },

		{ "GetChestSize",	wikiGetChestSize,	METH_VARARGS },
		{ "GetChestData",	wikiGetChestData,	METH_VARARGS },

		{ "GetSpecialInfoSize",	wikiGetSpecialInfoSize,	METH_VARARGS },
		{ "GetSpecialInfoData",	wikiGetSpecialInfoData,	METH_VARARGS },

		{ "GetMobInfoSize",	wikiGetMobInfoSize,	METH_VARARGS },
		{ "GetMobInfoData",	wikiGetMobInfoData,	METH_VARARGS },

		{ "ReadData",	wikiReadData,	METH_VARARGS },

		{ "GetRefineMaxLevel",	wikiGetRefineMaxLevel,	METH_VARARGS },

		{ "GetItemDropFromChest",	wikiGetItemDropFromChest,	METH_VARARGS },
		{ "GetItemDropFromMonster",	wikiGetItemDropFromMonster,	METH_VARARGS },

		{ "SetBackground",				renderTargetSetWikiBackground,	METH_VARARGS },

		{ "GetFreeModelViewID", wikiGetFreeModelViewID, METH_VARARGS },
		{ "RegisterModelViewWindow", wikiRegisterModelViewWindow, METH_VARARGS },
		{ "ManageModelViewVisibility", wikiManageModelViewVisibility, METH_VARARGS },
		{ "ShowModelViewManager", wikiShowModelViewManager, METH_VARARGS },
		{ "SetModelViewModel", wikiSetModelViewModel, METH_VARARGS },
		{ "SetWeaponModel", wikiSetWeaponModel, METH_VARARGS },
#ifdef ENABLE_AURA_COSTUME_SYSTEM
		{ "SetAuraModel", wikiSetAuraModel, METH_VARARGS },
#endif
#ifdef ENABLE_ACCE_COSTUME_SYSTEM
		{ "SetAcceModel", wikiSetAcceModel, METH_VARARGS },
#endif

		{ "SetArmorEffectModel", wikiSetArmorEffectModel, METH_VARARGS },
		{ "SetWeaponEffectModel", wikiSetWeaponEffectModel, METH_VARARGS },
		{ "SetScale", wikiSetScale, METH_VARARGS },

		{ "SetModelForm", wikiSetModelForm, METH_VARARGS },
		{ "SetModelHair", wikiSetModelHair, METH_VARARGS },
		{ "SetModelV3Eye", wikiSetModelV3Eye, METH_VARARGS },
		{ "SetModelV3Target", wikiSetModelV3Target, METH_VARARGS },

		{ "GetCubeData", wikiGetCubeData, METH_VARARGS },
		{ "GetCubeSize", wikiCubeSize, METH_VARARGS },
		{ "GetCubeCostdata", wikiGetCubeCostdata, METH_VARARGS },
		{ "GetCubeItemsSize", wikiGetCubeItemsSize, METH_VARARGS },
		{ "GetCubeNpcVnum", wikiGetCubeNpcVnum, METH_VARARGS },

		{ "GetShopSize",		wikiGetShopSize, METH_VARARGS },
		{ "GetShopNpcSize",		wikiGetShopNpcSize, METH_VARARGS },
		{ "GetShopItemVnums",	wikiGetShopItemVnums, METH_VARARGS },
		{ "GetShopNpcVnum",		wikiGetShopNpcVnum, METH_VARARGS },

		{ NULL, NULL, NULL },
	};
	PyObject* poModule = Py_InitModule("wiki", s_methods);

	PyModule_AddIntConstant(poModule, "WIKI_RENDER_MODULE_DELETE", CPythonWikiRenderTarget::DELETE_PARM);
	PyModule_AddIntConstant(poModule, "WIKI_RENDER_MODULE_START", CPythonWikiRenderTarget::START_MODULE);
}
#endif

