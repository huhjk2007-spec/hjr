#include "stdafx.h"
#include "char.h"
#include "group_text_parse_tree.h"
#include "locale_service.h"
#include "item_manager.h"
#include "item.h"
#include "AutoGiveItems.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
CAutoGiveItems::CAutoGiveItems()
{
}

CAutoGiveItems::~CAutoGiveItems()
{
}

bool CAutoGiveItems::Load()
{
	char c_pszFileName[FILE_MAX_LEN];
	snprintf(c_pszFileName, sizeof(c_pszFileName), "%s/basic_items.json", LocaleService_GetBasePath().c_str());

	std::ifstream f(c_pszFileName);
	if (!f.is_open())
		return false;

	nlohmann::json json;
	f >> json;
	f.close();

	try
	{
		for (const auto& basicItemsJson : json)
		{
			AutoGiveData::SAutoGiveItems m = {};

			if (!basicItemsJson.contains("Race"))
			{
				sys_err("%s: Missing or invalid property 'Race' in JSON object", c_pszFileName);
				return false;
			}
			m.bRace = GetRaceValue(basicItemsJson["Race"].get<std::string>());

			if (!basicItemsJson.contains("Items"))
			{
				sys_err("%s: Missing or invalid property 'Items' in JSON object", c_pszFileName);
				return false;
			}

			for (const auto& itemsJson : basicItemsJson["Items"])
			{
				AutoGiveData::SItems r = {};
				r.vnum = itemsJson["vnum"].get<uint32_t>(); 
				r.count = itemsJson["count"].get<uint32_t>();
				r.IsEquip = itemsJson["IsEquip"].get<uint8_t>();
				if (itemsJson.count("attr") > 0) // check if "attr" exists
				{
					auto attrJson = itemsJson["attr"];
					for (int k = 0; k < ITEM_ATTRIBUTE_NORM_END && k < attrJson.size(); k++)
					{
						r.attr[k].attr_type = attrJson[k]["attr_type"];
						r.attr[k].attr_value = attrJson[k]["attr_value"];
					}
				}
				m.vItems.emplace_back(r);
			}
			
			
			for (const auto& itemsJson : basicItemsJson["Skills"])
			{
				AutoGiveData::SSkills s = {};
				s.skillVnum = itemsJson["Vnum"].get<uint8_t>(); 
				s.skillLevel = itemsJson["Level"].get<uint8_t>();
				m.vSkills.emplace_back(s);
			}
			
			m_basicitems.emplace(m.bRace, m);
		}
	}
	catch (std::exception& e)
	{
		sys_err("AutoGiveItems: Couldn't parse json content Error: %s\n", e.what());
		return false;
	}
	return true;
}

uint8_t CAutoGiveItems::GetRaceValue(const std::string& race)
{
	const std::map<std::string, uint8_t> raceMap = {
		{"WARRIOR_M", 0},
		{"ASSASSIN_W", 1},
		{"SURA_M", 2},
		{"SHAMAN_W", 3},
		{"WARRIOR_W",4},
		{"ASSASSIN_M", 5},
		{"SURA_W", 6},
		{"SHAMAN_M", 7}
	};

	auto it =raceMap.find(race);
	if (it != raceMap.end())
		return it->second;
	else
		return 1;
}

void CAutoGiveItems::AutoGiveItems(LPCHARACTER ch)
{
	// Check if the character is valid and is a player character
	if (!ch || !ch->IsPC())
		return;

	// Check if the basic items have already been given
	if (ch->GetQuestFlag("player.basic_items") > 0)
		return;

	const auto& autoGiveItems = m_basicitems.find(ch->GetRaceNum())->second;
	for (const auto& item : autoGiveItems.vItems)
	{
		if (item.IsEquip)
		{
			auto pItem = ITEM_MANAGER::instance().CreateItem(item.vnum);
			if (!pItem || !pItem->EquipTo(ch, pItem->FindEquipCell(ch)))
			{
				sys_err("AutoGiveItems: Failed to give item to player [%d], item id [%d]", ch->GetPlayerID(), item.vnum);
				M2_DESTROY_ITEM(pItem);
				return;
			}
			pItem->ClearAttribute();
			for (int k = 0; k < ITEM_ATTRIBUTE_NORM_END; k++)
				pItem->SetForceAttribute(k, item.attr[k].attr_type, item.attr[k].attr_value);
		}
		else
		{
			if (!ch->AutoGiveItem(item.vnum, item.count))
			{
				sys_err("AutoGiveItems: Failed to give item to player [%d], item id [%d]", ch->GetPlayerID(), item.vnum);
			}
		}
	}

	for (const auto& skill : autoGiveItems.vSkills)
		ch->SetSkillLevel(skill.skillVnum, skill.skillLevel);


	// Set quest flag
	ch->SetQuestFlag("player.basic_items", 1);


}