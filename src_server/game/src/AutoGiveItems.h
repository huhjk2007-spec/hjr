#pragma once

#include "../../common/item_length.h"

namespace AutoGiveData
{
	struct SAttr
	{
		uint8_t attr_type;
		uint32_t attr_value;
	};

	struct SItems
	{
		uint32_t vnum;
		uint32_t count;
		uint8_t IsEquip;
		SAttr attr[ITEM_ATTRIBUTE_NORM_END]; // ITEM_ATTRIBUTE_NORM_END = 5
	};
	struct SSkills
	{
		uint8_t skillVnum;
		uint8_t skillLevel;
	};
	struct SAutoGiveItems
	{
		uint8_t bRace;
		std::vector<SItems> vItems;
		std::vector<SSkills> vSkills;
	};
}

class CAutoGiveItems : public singleton<CAutoGiveItems>
{
	public:
		CAutoGiveItems();
		~CAutoGiveItems();
		
		using basicitemsMap = std::unordered_map<uint8_t, AutoGiveData::SAutoGiveItems>;

		bool Load();
		void Clear();
		void AutoGiveItems(LPCHARACTER ch);
		uint8_t GetRaceValue(const std::string& race);
	private:
		basicitemsMap m_basicitems;

};