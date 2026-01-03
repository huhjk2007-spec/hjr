#ifndef __INC_METIN_II_GAME_SHOP_MANAGER_H__
#define __INC_METIN_II_GAME_SHOP_MANAGER_H__

class CShop;
typedef class CShop * LPSHOP;

class CShopManager : public singleton<CShopManager>
{
public:
	typedef std::map<DWORD, CShop *> TShopMap;

public:
	CShopManager();
	virtual ~CShopManager();

	bool	Initialize(TShopTable * table, int size);
#if defined(ENABLE_RENEWAL_SHOPEX)
	bool	InitializeShopEX(TShopTable* table, int size);
#endif
	void	Destroy();

	LPSHOP	Get(DWORD dwVnum);
	LPSHOP	GetByNPCVnum(DWORD dwVnum);

	bool	StartShopping(LPCHARACTER pkChr, LPCHARACTER pkShopKeeper, int iShopVnum = 0);
	void	StopShopping(LPCHARACTER ch);

	void	Buy(LPCHARACTER ch, BYTE pos);
	void	Sell(LPCHARACTER ch, CellType bCell, CountType bCount=0);

	LPSHOP	CreatePCShop(LPCHARACTER ch, TShopItemTable * pTable, BYTE bItemCount);
	LPSHOP	FindPCShop(DWORD dwVID);
	void	DestroyPCShop(LPCHARACTER ch);

private:
	TShopMap	m_map_pkShop;
	TShopMap	m_map_pkShopByNPCVnum;
	TShopMap	m_map_pkShopByPC;

	bool	ReadShopTableEx(const char* stFileName);

#if defined(ENABLE_GEM_SYSTEM) && defined(ENABLE_GEM_SHOP)
public:
	bool InitializeGemShop(TGemShopTable* table, int size);
	uint32_t GemShopGetRandomId(uint32_t dwRow);
	uint32_t GemShopGetVnumById(int id);
	CountType GemShopGetCountById(int id);
	uint32_t GemShopGetPriceById(int id);

private:
	int m_iGemShopTableSize;
	TGemShopTable* m_pGemShopTable{};
#endif

};

#endif
//martysama0134's 2022
