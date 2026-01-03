#include "stdafx.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

#ifdef ENABLE_TITLE_SYSTEM
#include "desc_client.h"
#include "desc_manager.h"
#include "char.h"
#include "item.h"
#include "TitleSystem.h"
#include "ItemUtils.h"
#include <fstream>

CTitleSystem::CTitleSystem()
{
}

CTitleSystem::~CTitleSystem()
{
	m_stTitle = "";
	m_mapTitlesByID.clear();
}

void CTitleSystem::Initialize()
{
	if (!m_mapTitlesByID.empty())
		m_mapTitlesByID.clear();

	char c_pszFileName[FILE_MAX_LEN];
	snprintf(c_pszFileName, sizeof(c_pszFileName), "%s/titlesystem.json", LocaleService_GetBasePath().c_str());

	std::ifstream file(c_pszFileName);
	if (!file.is_open())
		return;

	json jsonData;
	file >> jsonData;
	file.close();

	for (const auto& titleData : jsonData)
	{
		TTitleTable table;
		table.dwID = titleData["id"];
		strlcpy(table.szTitle, titleData["szTitle"].get<std::string>().c_str(), sizeof(table.szTitle));
		std::string hexColor = titleData["szColorHEX"];
		table.dwColor = std::stoul(hexColor, nullptr, 16);
		m_mapTitlesByID.insert(std::make_pair(table.dwID, table));
	}
}

void CTitleSystem::SetTitleString(const std::string& title)
{
	m_stTitle = title;
}

void CTitleSystem::UseTitleItem(bool bEquip, int iValue0)
{
	if (bEquip)
		SetTitleString(GetTitleFromDatabase(iValue0));
	else
		SetTitleString("");
}

DWORD CTitleSystem::GetColorFromDatabase(int iValue0) const
{
	const auto& it = m_mapTitlesByID.find(iValue0);
	if (it == m_mapTitlesByID.end())
		return 0;
	return it->second.dwColor;
}

std::string CTitleSystem::GetTitleFromDatabase(int iValue0) const
{
	const auto& it = m_mapTitlesByID.find(iValue0);
	if (it == m_mapTitlesByID.end())
		return "";
	return it->second.szTitle;
}

std::pair<std::string, DWORD> CTitleSystem::GetTitleString(LPCHARACTER pkChar)
{
	if (!pkChar->IsPC())
		return std::make_pair("", 0);
	
	auto *pkTitleItem = FindToggleItem(pkChar, true, TOGGLE_TITLE); // Finding Activated title
	if (pkTitleItem)
	{
		int iTitleID = pkTitleItem->GetValue(ITEM_VALUE_TITTLE_ID);
		std::string szTitle = GetTitleFromDatabase(iTitleID);

		return std::make_pair(szTitle, GetColorFromDatabase(iTitleID));
	}
	else
	{
		return std::make_pair("", 0);
	}
}
#endif
