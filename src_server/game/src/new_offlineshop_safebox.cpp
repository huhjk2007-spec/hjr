#include "stdafx.h"
#include "../../common/tables.h"
#include "packet.h"
#include "item.h"
#include "char.h"
#include "item_manager.h"
#include "desc.h"
#include "char_manager.h"
#include "new_offlineshop.h"
#include "new_offlineshop_manager.h"

#ifdef __ENABLE_NEW_OFFLINESHOP__
namespace offlineshop
{
	/*
	strcture
	-	vector of items
	-	amount of valute
	-	owner character

	metodhs
	- 	constructor which set the character owner

	-	setitems to set items when created object
	-	setvalute to set the valute when created object

	-	additem to add an item in the stock
	-	removeitem to remove item in the stock

	-	addvalute to add amount to the valute counts
	-	removevalute to remove amount to the valute counts (return false if val>amount)

	-	getitem to easly find item by id
	-	getvalutes to get the amounts 
	-	getitems to get a pointer to the item vectors

	-	getowner to get the character owner
	*/

	CShopSafebox::CShopSafebox(LPCHARACTER chOwner)
	{
		ZeroObject(m_valutes);
		m_pkOwner = chOwner;
	}

	CShopSafebox::CShopSafebox()
	{
		ZeroObject(m_valutes);
		m_pkOwner = nullptr;
	}

	CShopSafebox::CShopSafebox(const CShopSafebox& rCopy)
	{
		CopyObject(m_valutes , rCopy.m_valutes);
		CopyContainer(m_vecItems , rCopy.m_vecItems);
		m_pkOwner = rCopy.m_pkOwner;
	}

	CShopSafebox::~CShopSafebox()
	{
	}

	void CShopSafebox::SetOwner(LPCHARACTER ch)
	{
		m_pkOwner = ch;
	}

	void CShopSafebox::SetItems(VECITEM * pVec)
	{
		CopyContainer(m_vecItems, *pVec);
	}

	void CShopSafebox::SetValuteAmount(SValuteAmount val)
	{
		CopyObject(m_valutes, val);
	}

	bool CShopSafebox::AddItem(CShopItem * pItem)
	{
		CShopItem* pSearch=NULL;
		if(GetItem(pItem->GetID(), &pSearch))
		{
			return false;
		}
		m_vecItems.push_back(CShopItem(*pItem));
		return true;
	}

	bool CShopSafebox::RemoveItem(DWORD dwItemID)
	{
		for (VECITEM::iterator it = m_vecItems.begin();
			it != m_vecItems.end();
			it++)
		{
			if (dwItemID == it->GetID())
			{
				m_vecItems.erase(it);
				return true;
			}
		}
		return false;
	}

	void CShopSafebox::AddValute(SValuteAmount val)
	{
		m_valutes+=(val);
	}

	bool CShopSafebox::RemoveValute(SValuteAmount val)
	{
		if(m_valutes.illYang < val.illYang)
		{
			return false;
		}

		m_valutes -= val;
		return true;
	}

	CShopSafebox::VECITEM * CShopSafebox::GetItems()
	{
		return &m_vecItems;
	}

	CShopSafebox::SValuteAmount CShopSafebox::GetValutes()
	{
		return m_valutes;
	}

	bool CShopSafebox::GetItem(DWORD dwItemID, CShopItem ** ppItem)
	{
		for (VECITEM::iterator it = m_vecItems.begin();
			it != m_vecItems.end();
			it++)
		{
			if (dwItemID == it->GetID())
			{
				*ppItem = &(*it);
				return true;
			}
		}
		return false;
	}

	LPCHARACTER CShopSafebox::GetOwner()
	{
		return m_pkOwner;
	}

	bool CShopSafebox::RefreshToOwner(LPCHARACTER ch)
	{
		if(!ch && !m_pkOwner)
		{
			 return false;
		}

		if(!ch)
		{
			ch=m_pkOwner;
		}

		TValutesInfo valute;
		valute.illYang = m_valutes.illYang;
		OFFSHOP_DEBUG("valute %lld , items count %u", valute.illYang, m_vecItems.size());
		GetManager().SendShopSafeboxRefresh(ch , valute, m_vecItems);
		return true;
	}
}
#endif