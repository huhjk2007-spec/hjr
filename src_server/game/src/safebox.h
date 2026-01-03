#pragma once
#include <memory>

class CHARACTER;
class CItem;
class CGrid;

class CSafebox
{
public:
	CSafebox(LPCHARACTER pkChrOwner, int iSize, DWORD dwGold);
	~CSafebox();

	void			ItemPacket(DWORD dwPos);
	bool			Add(DWORD dwPos, LPITEM pkItem);
	LPITEM			Get(DWORD dwPos);
	LPITEM			Remove(DWORD dwPos);
	void			ChangeSize(int iSize);

	bool			MoveItem(CellType bCell, CellType bDestCell, CountType count);
	LPITEM			GetItem(CellType bCell);

	void			Save();

	bool			IsEmpty(DWORD dwPos, BYTE bSize);
#if defined(ITEM_CHECKINOUT_UPDATE)
	int				GetEmptySafebox(BYTE size);
#endif
	bool			IsValidPosition(DWORD dwPos);

	void			SetWindowMode(BYTE bWindowMode);
	unsigned int	GetGridTotalSize() const;

protected:
	void		__Destroy();

	LPCHARACTER	m_pkChrOwner;
	LPITEM		m_pkItems[SAFEBOX_MAX_NUM];
	int			m_iSize;
	long		m_lGold;
	BYTE		m_bWindowMode;
	std::vector<std::shared_ptr<CGrid>> v_Grid;
};