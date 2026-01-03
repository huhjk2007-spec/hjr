#ifndef METIN2_SERVER_GAME_GTELEPORTMANAGER_HPP
#define METIN2_SERVER_GAME_GTELEPORTMANAGER_HPP

#ifdef ENABLE_TELEPORT_SYSTEM
#include "../../common/tables.h"
#include "packet.h"

class CTeleportManager : public singleton<CTeleportManager>
{
	public:
		CTeleportManager();
		~CTeleportManager();

		typedef std::map<std::tuple<WORD, WORD, std::string>, TTeleportData> TTeleportDataMap; // by Type,index,subIndex

		void Initialize(TTeleportData* pData, size_t size);
		TTeleportData* GetTeleportData(WORD wIndex, WORD wSubIndex, const std::string& szType);

		int GetTeleportTypeValue(const std::string strTypeName);
		std::string GetTeleportTypeString(BYTE bType);

		void BoostTypeValueMap();
		void WarpTeleport(LPCHARACTER ch, const TPacketCGTeleportInfo* p);
	private:
		TTeleportDataMap m_mapTeleport_data;
		std::unordered_map<std::string, int> m_mapTeleportTypeValue;
};
#endif
#endif
