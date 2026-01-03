#include "StdAfx.h"
#include "PythonSystem.h"
#include "PythonApplication.h"

#define DEFAULT_VALUE_ALWAYS_SHOW_NAME		true

#if defined(__BL_HIDE_EFFECT__)
bool CPythonSystem::GetBLEffectOption(std::uint8_t idx)
{
	switch (idx)
	{
	case 0: // BUFF
		return m_Config.bBuffEffect;
	case 1: // SKILL
		return m_Config.bSkillEffect;
	default:
		return false;
	}
}

void CPythonSystem::SetBLEffectOption(std::uint8_t idx, bool ret)
{
	switch (idx)
	{
	case 0: // BUFF
		m_Config.bBuffEffect = ret;
		break;
	case 1: // SKILL
		m_Config.bSkillEffect = ret;
		break;
	default:
		return;
	}
	CEffectManager::Instance().HideOnSomeEffects(idx, ret);
}
#endif

void CPythonSystem::SetInterfaceHandler(PyObject * poHandler)
{
//	if (m_poInterfaceHandler)
//		Py_DECREF(m_poInterfaceHandler);

	m_poInterfaceHandler = poHandler;

//	if (m_poInterfaceHandler)
//		Py_INCREF(m_poInterfaceHandler);
}

void CPythonSystem::DestroyInterfaceHandler()
{
	m_poInterfaceHandler = NULL;
}

void CPythonSystem::SaveWindowStatus(int iIndex, int iVisible, int iMinimized, int ix, int iy, int iHeight)
{
	m_WindowStatus[iIndex].isVisible	= iVisible;
	m_WindowStatus[iIndex].isMinimized	= iMinimized;
	m_WindowStatus[iIndex].ixPosition	= ix;
	m_WindowStatus[iIndex].iyPosition	= iy;
	m_WindowStatus[iIndex].iHeight		= iHeight;
}

void CPythonSystem::GetDisplaySettings()
{
	memset(m_ResolutionList, 0, sizeof(TResolution) * RESOLUTION_MAX_NUM);
	m_ResolutionCount = 0;

	LPDIRECT3D8 lpD3D = CPythonGraphic::Instance().GetD3D();

	D3DADAPTER_IDENTIFIER8 d3dAdapterIdentifier;
	D3DDISPLAYMODE d3ddmDesktop;

	lpD3D->GetAdapterIdentifier(0, D3DENUM_NO_WHQL_LEVEL, &d3dAdapterIdentifier);
	lpD3D->GetAdapterDisplayMode(0, &d3ddmDesktop);

	DWORD dwNumAdapterModes = lpD3D->GetAdapterModeCount(0);

	for (UINT iMode = 0; iMode < dwNumAdapterModes; iMode++)
	{
		D3DDISPLAYMODE DisplayMode;
		lpD3D->EnumAdapterModes(0, iMode, &DisplayMode);
		DWORD bpp = 0;

		if (DisplayMode.Width < 800 || DisplayMode.Height < 600)
			continue;

		if (DisplayMode.Format == D3DFMT_R5G6B5)
			bpp = 16;
		else if (DisplayMode.Format == D3DFMT_X8R8G8B8)
			bpp = 32;
		else
			continue;

		int check_res = false;

		for (int i = 0; !check_res && i < m_ResolutionCount; ++i)
		{
			if (m_ResolutionList[i].bpp != bpp ||
				m_ResolutionList[i].width != DisplayMode.Width ||
				m_ResolutionList[i].height != DisplayMode.Height)
				continue;

			int check_fre = false;

			for (int j = 0; j < m_ResolutionList[i].frequency_count; ++j)
			{
				if (m_ResolutionList[i].frequency[j] == DisplayMode.RefreshRate)
				{
					check_fre = true;
					break;
				}
			}

			if (!check_fre)
				if (m_ResolutionList[i].frequency_count < FREQUENCY_MAX_NUM)
					m_ResolutionList[i].frequency[m_ResolutionList[i].frequency_count++] = DisplayMode.RefreshRate;

			check_res = true;
		}

		if (!check_res)
		{
			if (m_ResolutionCount < RESOLUTION_MAX_NUM)
			{
				m_ResolutionList[m_ResolutionCount].width			= DisplayMode.Width;
				m_ResolutionList[m_ResolutionCount].height			= DisplayMode.Height;
				m_ResolutionList[m_ResolutionCount].bpp				= bpp;
				m_ResolutionList[m_ResolutionCount].frequency[0]	= DisplayMode.RefreshRate;
				m_ResolutionList[m_ResolutionCount].frequency_count	= 1;

				++m_ResolutionCount;
			}
		}
	}
}

int	CPythonSystem::GetResolutionCount()
{
	return m_ResolutionCount;
}

int CPythonSystem::GetFrequencyCount(int index)
{
	if (index >= m_ResolutionCount)
		return 0;

    return m_ResolutionList[index].frequency_count;
}

bool CPythonSystem::GetResolution(int index, OUT DWORD *width, OUT DWORD *height, OUT DWORD *bpp)
{
	if (index >= m_ResolutionCount)
		return false;

	*width = m_ResolutionList[index].width;
	*height = m_ResolutionList[index].height;
	*bpp = m_ResolutionList[index].bpp;
	return true;
}

bool CPythonSystem::GetFrequency(int index, int freq_index, OUT DWORD *frequncy)
{
	if (index >= m_ResolutionCount)
		return false;

	if (freq_index >= m_ResolutionList[index].frequency_count)
		return false;

	*frequncy = m_ResolutionList[index].frequency[freq_index];
	return true;
}

int	CPythonSystem::GetResolutionIndex(DWORD width, DWORD height, DWORD bit)
{
	DWORD re_width, re_height, re_bit;
	int i = 0;

	while (GetResolution(i, &re_width, &re_height, &re_bit))
	{
		if (re_width == width)
			if (re_height == height)
				if (re_bit == bit)
					return i;
		i++;
	}

	return 0;
}

int	CPythonSystem::GetFrequencyIndex(int res_index, DWORD frequency)
{
	DWORD re_frequency;
	int i = 0;

	while (GetFrequency(res_index, i, &re_frequency))
	{
		if (re_frequency == frequency)
			return i;

		i++;
	}

	return 0;
}

DWORD CPythonSystem::GetWidth()
{
	return m_Config.width;
}

DWORD CPythonSystem::GetHeight()
{
	return m_Config.height;
}
DWORD CPythonSystem::GetBPP()
{
	return m_Config.bpp;
}
DWORD CPythonSystem::GetFrequency()
{
	return m_Config.frequency;
}

bool CPythonSystem::IsNoSoundCard()
{
	return m_Config.bNoSoundCard;
}

bool CPythonSystem::IsSoftwareCursor()
{
	return m_Config.is_software_cursor;
}

float CPythonSystem::GetMusicVolume()
{
	return m_Config.music_volume;
}

int CPythonSystem::GetSoundVolume()
{
	return m_Config.voice_volume;
}

void CPythonSystem::SetMusicVolume(float fVolume)
{
	m_Config.music_volume = fVolume;
}

void CPythonSystem::SetSoundVolumef(float fVolume)
{
	m_Config.voice_volume = int(5 * fVolume);
}

int CPythonSystem::GetDistance()
{
	return m_Config.iDistance;
}

int CPythonSystem::GetShadowLevel()
{
	return m_Config.iShadowLevel;
}

void CPythonSystem::SetShadowLevel(unsigned int level)
{
	m_Config.iShadowLevel = MIN(level, 5);
	CPythonBackground::instance().RefreshShadowLevel();
}

int CPythonSystem::IsSaveID()
{
	return m_Config.isSaveID;
}

const char * CPythonSystem::GetSaveID()
{
	return m_Config.SaveID;
}

bool CPythonSystem::isViewCulling()
{
	return m_Config.is_object_culling;
}

void CPythonSystem::SetSaveID(int iValue, const char * c_szSaveID)
{
	if (iValue != 1)
		return;

	m_Config.isSaveID = iValue;
	strncpy(m_Config.SaveID, c_szSaveID, sizeof(m_Config.SaveID) - 1);
}

CPythonSystem::TConfig * CPythonSystem::GetConfig()
{
	return &m_Config;
}

void CPythonSystem::SetConfig(TConfig * pNewConfig)
{
	m_Config = *pNewConfig;
}

void CPythonSystem::SetDefaultConfig()
{
	memset(&m_Config, 0, sizeof(m_Config));

	m_Config.width				= 1024;
	m_Config.height				= 768;
	m_Config.bpp				= 32;

#if defined( LOCALE_SERVICE_WE_JAPAN )
	m_Config.bWindowed			= true;
#else
	m_Config.bWindowed			= false;
#endif

	m_Config.is_software_cursor	= false;
	m_Config.is_object_culling	= true;
	m_Config.iDistance			= 3;

	m_Config.gamma				= 3;
	m_Config.music_volume		= 1.0f;
	m_Config.voice_volume		= 5;

	m_Config.bDecompressDDS		= 0;
	m_Config.bSoftwareTiling	= 0;
	m_Config.iShadowLevel		= 3;
	m_Config.bViewChat			= true;
	m_Config.bAlwaysShowName	= DEFAULT_VALUE_ALWAYS_SHOW_NAME;
	m_Config.bShowDamage		= true;
	m_Config.bShowSalesText		= true;
#if defined(__BL_HIDE_EFFECT__)
	m_Config.bBuffEffect = true;
	m_Config.bSkillEffect = true;
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
	m_Config.bShowMobAIFlag		= true;
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBLEVEL)
	m_Config.bShowMobLevel		= true;
#endif
#if defined(ENABLE_FOV_OPTION)
	m_Config.fFOV = c_fDefaultCameraPerspective;
#endif
#ifdef ENABLE_FOG_FIX
	m_Config.bFogMode = true;
#endif
#ifdef ENABLE_HIDE_NPC
	m_Config.bHidePets = false;
	m_Config.bHideGrowthPets = false;
	m_Config.bHideMounts = false;
#endif
#ifdef ENABLE_MODELS_HIDE_SYSTEM
	m_Config.bHidePets = false;
	m_Config.bHideMounts = false;
#endif
#ifdef ENABLE_BUFFI_HIDE_SYSTEM
	m_Config.bHideBuffi = false;
#endif

#ifdef ENABLE_HIDE_COSTUME_SYSTEM
	m_Config.bHideBodyCostume = false;
	m_Config.bHideHairCostume = false;
	m_Config.bHideAcceCostume = false;
	m_Config.bHideWeaponCostume = false;
	m_Config.bHideAuraCostume = false;
	m_Config.bHideBodyEffect = false;
	m_Config.bHideWeaponEffect = false;
#endif

#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
	m_Config.bNightMode = true;
	m_Config.bSnowMode = true;
	m_Config.bSnowTextureMode = true;
#endif
#ifdef ENABLE_MAP_OBJECT_OPTIMIZATION
	m_Config.fobjectDist = 25600.0;
#endif
	for (int i = 0; i < 3; i++)
	{
		m_Config.WeathersTable[i] = 0;
	}

}

bool CPythonSystem::IsWindowed()
{
	return m_Config.bWindowed;
}

bool CPythonSystem::IsViewChat()
{
	return m_Config.bViewChat;
}

void CPythonSystem::SetViewChatFlag(int iFlag)
{
	m_Config.bViewChat = iFlag == 1 ? true : false;
}

bool CPythonSystem::IsAlwaysShowName()
{
	return m_Config.bAlwaysShowName;
}

void CPythonSystem::SetAlwaysShowNameFlag(int iFlag)
{
	m_Config.bAlwaysShowName = iFlag == 1 ? true : false;
}

bool CPythonSystem::IsShowDamage()
{
	return m_Config.bShowDamage;
}

void CPythonSystem::SetShowDamageFlag(int iFlag)
{
	m_Config.bShowDamage = iFlag == 1 ? true : false;
}

bool CPythonSystem::IsShowSalesText()
{
	return m_Config.bShowSalesText;
}

void CPythonSystem::SetShowSalesTextFlag(int iFlag)
{
	m_Config.bShowSalesText = iFlag == 1 ? true : false;
}

#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
bool CPythonSystem::IsShowMobAIFlag()
{
	return m_Config.bShowMobAIFlag;
}

void CPythonSystem::SetShowMobAIFlagFlag(int iFlag)
{
	m_Config.bShowMobAIFlag = iFlag == 1 ? true : false;
}
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBLEVEL)
bool CPythonSystem::IsShowMobLevel()
{
	return m_Config.bShowMobLevel;
}

void CPythonSystem::SetShowMobLevelFlag(int iFlag)
{
	m_Config.bShowMobLevel = iFlag == 1 ? true : false;
}
#endif

#if defined(ENABLE_FOV_OPTION)
float CPythonSystem::GetFOV()
{
	return m_Config.fFOV;
}

void CPythonSystem::SetFOV(float fFlag)
{
	m_Config.fFOV = fMINMAX(c_fMinCameraPerspective, fFlag, c_fMaxCameraPerspective);
}
#endif

#ifdef ENABLE_FOG_FIX
void CPythonSystem::SetFogMode(int iFlag)
{
	m_Config.bFogMode = iFlag == 1 ? true : false;
}

bool CPythonSystem::IsFogMode()
{
	return m_Config.bFogMode;
}
#endif

bool CPythonSystem::IsAutoTiling()
{
	if (m_Config.bSoftwareTiling == 0)
		return true;

	return false;
}

void CPythonSystem::SetSoftwareTiling(bool isEnable)
{
	if (isEnable)
		m_Config.bSoftwareTiling=1;
	else
		m_Config.bSoftwareTiling=2;
}

bool CPythonSystem::IsSoftwareTiling()
{
	if (m_Config.bSoftwareTiling==1)
		return true;

	return false;
}

bool CPythonSystem::IsUseDefaultIME()
{
	return m_Config.bUseDefaultIME;
}

bool CPythonSystem::LoadConfig()
{
	FILE * fp = NULL;

	if (NULL == (fp = fopen("metin2.cfg", "rt")))
		return false;

	char buf[256];
	char command[256];
	char value[256];

	while (fgets(buf, 256, fp))
	{
		if (sscanf(buf, " %s %s\n", command, value) == EOF)
			break;

		if (!stricmp(command, "WIDTH"))
			m_Config.width		= atoi(value);
		else if (!stricmp(command, "HEIGHT"))
			m_Config.height	= atoi(value);
		else if (!stricmp(command, "BPP"))
			m_Config.bpp		= atoi(value);
		else if (!stricmp(command, "FREQUENCY"))
			m_Config.frequency = atoi(value);
		else if (!stricmp(command, "SOFTWARE_CURSOR"))
			m_Config.is_software_cursor = atoi(value) ? true : false;
		else if (!stricmp(command, "OBJECT_CULLING"))
			m_Config.is_object_culling = atoi(value) ? true : false;
		else if (!stricmp(command, "VISIBILITY"))
			m_Config.iDistance = atoi(value);
		else if (!stricmp(command, "MUSIC_VOLUME")) {
			if(strchr(value, '.') == 0) { // Old compatiability
				m_Config.music_volume = pow(10.0f, (-1.0f + (((float) atoi(value)) / 5.0f)));
				if(atoi(value) == 0)
					m_Config.music_volume = 0.0f;
			} else
				m_Config.music_volume = atof(value);
		} else if (!stricmp(command, "VOICE_VOLUME"))
			m_Config.voice_volume = (char) atoi(value);
		else if (!stricmp(command, "GAMMA"))
			m_Config.gamma = atoi(value);
		else if (!stricmp(command, "IS_SAVE_ID"))
			m_Config.isSaveID = atoi(value);
		else if (!stricmp(command, "SAVE_ID"))
			strncpy(m_Config.SaveID, value, 20);
		else if (!stricmp(command, "WINDOWED"))
		{
			m_Config.bWindowed = atoi(value) == 1 ? true : false;
		}
		else if (!stricmp(command, "USE_DEFAULT_IME"))
			m_Config.bUseDefaultIME = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "SOFTWARE_TILING"))
			m_Config.bSoftwareTiling = atoi(value);
		else if (!stricmp(command, "SHADOW_LEVEL"))
			m_Config.iShadowLevel = atoi(value);
		else if (!stricmp(command, "DECOMPRESSED_TEXTURE"))
			m_Config.bDecompressDDS = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "NO_SOUND_CARD"))
			m_Config.bNoSoundCard = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "VIEW_CHAT"))
			m_Config.bViewChat = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "ALWAYS_VIEW_NAME"))
			m_Config.bAlwaysShowName = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "SHOW_DAMAGE"))
			m_Config.bShowDamage = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "SHOW_SALESTEXT"))
			m_Config.bShowSalesText = atoi(value) == 1 ? true : false;
#if defined(__BL_HIDE_EFFECT__)
		else if (!stricmp(command, "BUFF_EFFECT"))
			SetBLEffectOption(0, (atoi(value) == 1));
		else if (!stricmp(command, "SKILL_EFFECT"))
			SetBLEffectOption(1, (atoi(value) == 1));
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
		else if (!stricmp(command, "SHOW_MOBAIFLAG"))
			m_Config.bShowMobAIFlag = atoi(value) == 1 ? true : false;
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBLEVEL)
		else if (!stricmp(command, "SHOW_MOBLEVEL"))
			m_Config.bShowMobLevel = atoi(value) == 1 ? true : false;
#endif
#ifdef ENABLE_MAP_OBJECT_OPTIMIZATION
		else if (!stricmp(command, "OBJECT_DIST"))
			m_Config.fobjectDist = atof(value) > 25600.0 ? 25600.0 : atof(value);
#endif
#if defined(ENABLE_FOV_OPTION)
		else if (!stricmp(command, "FOV"))
			m_Config.fFOV = atof(value);
#endif
#ifdef ENABLE_FOG_FIX
		else if (!stricmp(command, "FOG_MODE_ON"))
			m_Config.bFogMode = atoi(value) == 1 ? true : false;
#endif
#ifdef ENABLE_HIDE_NPC
		else if (!stricmp(command, "HIDE_PETS"))
			m_Config.bHidePets = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_GROWTH_PETS"))
			m_Config.bHideGrowthPets = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_MOUNTS"))
			m_Config.bHideMounts = atoi(value) == 1 ? true : false;
#endif
#ifdef ENABLE_MODELS_HIDE_SYSTEM
		else if (!stricmp(command, "HIDE_PETS"))
			m_Config.bHidePets = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_MOUNTS"))
			m_Config.bHideMounts = atoi(value) == 1 ? true : false;
#ifdef ENABLE_BUFFI_HIDE_SYSTEM
		else if (!stricmp(command, "HIDE_BUFFI"))
			m_Config.bHideBuffi = atoi(value) == 1 ? true : false;
#endif
#endif
#ifdef ENABLE_HIDE_COSTUME_SYSTEM
		else if (!stricmp(command, "HIDE_BODY_COSTUME"))
			m_Config.bHideBodyCostume = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_HAIR_COSTUME"))
			m_Config.bHideHairCostume = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_ACCE_COSTUME"))
			m_Config.bHideAcceCostume = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_WEAPON_COSTUME"))
			m_Config.bHideWeaponCostume = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_AURA_COSTUME"))
			m_Config.bHideAuraCostume = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_BODY_EFFECT"))
			m_Config.bHideBodyEffect = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "HIDE_WEAPON_EFFECT"))
			m_Config.bHideWeaponEffect = atoi(value) == 1 ? true : false;
#endif
#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
		else if (!stricmp(command, "NIGHT_MODE_ON"))
			m_Config.bNightMode = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "SNOW_MODE_ON"))
			m_Config.bSnowMode = atoi(value) == 1 ? true : false;
		else if (!stricmp(command, "SNOW_TEXTURE_MODE"))
			m_Config.bSnowTextureMode = atoi(value) == 1 ? true : false;
#endif
#if defined(__ENABLE_EFFECT_HIDE__)
		else if (!stricmp(command, "HIDE_PLAYER_EFFECT"))
			SetEffectOption(EFFECT_OPTION_PLAYER, (atoi(value) == 1));
		else if (!stricmp(command, "HIDE_MONSTER_EFFECT"))
			SetEffectOption(EFFECT_OPTION_MONSTER, (atoi(value) == 1));
		else if (!stricmp(command, "HIDE_NPC_EFFECT"))
			SetEffectOption(EFFECT_OPTION_NPC, (atoi(value) == 1));
		else if (!stricmp(command, "HIDE_ALL_EFFECT"))
			SetEffectOption(EFFECT_OPTION_ALL, (atoi(value) == 1));
#endif
#if defined(__ENABLE_WEATHER_SYSTEM__)
		else if (!stricmp(command, "OPTION_WEATHER_GROUND"))
			m_Config.WeathersTable[OPTION_WEATHER_GROUND] = atof(value);
		else if (!stricmp(command, "OPTION_WEATHER_SKY"))
			m_Config.WeathersTable[OPTION_WEATHER_SKY] = atof(value);
		else if (!stricmp(command, "OPTION_WEATHER_SNOW"))
			m_Config.WeathersTable[OPTION_WEATHER_SNOW] = atof(value);
#endif
#ifdef ENABLE_HIDE_EFFECTS_BY_DISTANCE
		else if (!stricmp(command, "EFFECT_DIST")) {
			m_Config.fEffectDist = atof(value);
		}
#endif
#ifdef ENABLE_HIDE_ENTITY_BY_DISTANCE
		else if (!stricmp(command, "NPC_DIST")) {
			m_Config.fNpcDist = atof(value);
		}
#endif
#ifdef ENABLE_HIDE_NAME_BY_DISTANCE
		else if (!stricmp(command, "TEXT_DIST")) {
			m_Config.fTextDist = atof(value);
		}
#endif
#ifdef ENABLE_HIDE_SHOPNAME_BY_DISTANCE
		else if (!stricmp(command, "SHOPTEXT_DIST")) {
			m_Config.fShopTextDist = atof(value);
		}
#endif
#ifdef ENABLE_HIDE_PC_OUTLINE
		else if (!stricmp(command, "PC_OUTLINE")) {
			m_Config.bPcOutline = atoi(value) == 1 ? true : false;
		}
#endif
#ifdef ENABLE_HIDE_NPC_OUTLINE
		else if (!stricmp(command, "NPC_OUTLINE")) {
			m_Config.bNpcOutline = atoi(value) == 1 ? true : false;
		}
#endif
	}

	if (m_Config.bWindowed)
	{
		unsigned screen_width = GetSystemMetrics(SM_CXFULLSCREEN);
		unsigned screen_height = GetSystemMetrics(SM_CYFULLSCREEN);

		if (m_Config.width >= screen_width)
		{
			m_Config.width = screen_width;
		}
		if (m_Config.height >= screen_height)
		{
			m_Config.height = screen_height;
		}
	}

	m_OldConfig = m_Config;

	fclose(fp);

//	Tracef("LoadConfig: Resolution: %dx%d %dBPP %dHZ Software Cursor: %d, Music/Voice Volume: %d/%d Gamma: %d\n",
//		m_Config.width,
//		m_Config.height,
//		m_Config.bpp,
//		m_Config.frequency,
//		m_Config.is_software_cursor,
//		m_Config.music_volume,
//		m_Config.voice_volume,
//		m_Config.gamma);

	return true;
}

bool CPythonSystem::SaveConfig()
{
	FILE *fp;

	if (NULL == (fp = fopen("metin2.cfg", "wt")))
		return false;

	fprintf(fp, "WIDTH						%d\n"
				"HEIGHT						%d\n"
				"BPP						%d\n"
				"FREQUENCY					%d\n"
				"SOFTWARE_CURSOR			%d\n"
				"OBJECT_CULLING				%d\n"
				"VISIBILITY					%d\n"
				"MUSIC_VOLUME				%.3f\n"
				"VOICE_VOLUME				%d\n"
				"GAMMA						%d\n"
				"IS_SAVE_ID					%d\n"
				"SAVE_ID					%s\n"
				"DECOMPRESSED_TEXTURE		%d\n",
				m_Config.width,
				m_Config.height,
				m_Config.bpp,
				m_Config.frequency,
				m_Config.is_software_cursor,
				m_Config.is_object_culling,
				m_Config.iDistance,
				m_Config.music_volume,
				m_Config.voice_volume,
				m_Config.gamma,
				m_Config.isSaveID,
				m_Config.SaveID,
				m_Config.bDecompressDDS);

	if (m_Config.bWindowed == 1)
		fprintf(fp, "WINDOWED				%d\n", m_Config.bWindowed);
	if (m_Config.bViewChat == 0)
		fprintf(fp, "VIEW_CHAT				%d\n", m_Config.bViewChat);
	if (m_Config.bAlwaysShowName != DEFAULT_VALUE_ALWAYS_SHOW_NAME)
		fprintf(fp, "ALWAYS_VIEW_NAME		%d\n", m_Config.bAlwaysShowName);
	if (m_Config.bShowDamage == 0)
		fprintf(fp, "SHOW_DAMAGE		%d\n", m_Config.bShowDamage);
	if (m_Config.bShowSalesText == 0)
		fprintf(fp, "SHOW_SALESTEXT		%d\n", m_Config.bShowSalesText);
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
	if (m_Config.bShowMobAIFlag == 0)
		fprintf(fp, "SHOW_MOBAIFLAG		%d\n", m_Config.bShowMobAIFlag);
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBLEVEL)
	if (m_Config.bShowMobLevel == 0)
		fprintf(fp, "SHOW_MOBLEVEL		%d\n", m_Config.bShowMobLevel);
#endif
#if defined(ENABLE_FOV_OPTION)
	fprintf(fp, "FOV						%.2f\n", m_Config.fFOV);
#endif
#ifdef ENABLE_FOG_FIX
	if (m_Config.bFogMode == 0)
		fprintf(fp, "FOG_MODE_ON		%d\n", m_Config.bFogMode);
#endif
#if defined(__ENABLE_EFFECT_HIDE__)
	fprintf(fp, "HIDE_PLAYER_EFFECT		%d\n", GetEffectOption(EFFECT_OPTION_PLAYER));
	fprintf(fp, "HIDE_MONSTER_EFFECT		%d\n", GetEffectOption(EFFECT_OPTION_MONSTER));
	fprintf(fp, "HIDE_NPC_EFFECT		%d\n", GetEffectOption(EFFECT_OPTION_NPC));
	fprintf(fp, "HIDE_ALL_EFFECT		%d\n", GetEffectOption(EFFECT_OPTION_ALL));
#endif
#if defined(__ENABLE_WEATHER_SYSTEM__)
	fprintf(fp, "OPTION_WEATHER_GROUND		%d\n", m_Config.WeathersTable[OPTION_WEATHER_GROUND]);
	fprintf(fp, "OPTION_WEATHER_SKY		%d\n", m_Config.WeathersTable[OPTION_WEATHER_SKY]);
	fprintf(fp, "OPTION_WEATHER_SNOW		%d\n", m_Config.WeathersTable[OPTION_WEATHER_SNOW]);
#endif
#ifdef ENABLE_MAP_OBJECT_OPTIMIZATION
	fprintf(fp, "OBJECT_DIST\t%.5f\n", m_Config.fobjectDist);
#endif
#ifdef ENABLE_HIDE_EFFECTS_BY_DISTANCE
	fprintf(fp, "EFFECT_DIST\t%.2f\n", m_Config.fEffectDist);
#endif
#ifdef ENABLE_HIDE_ENTITY_BY_DISTANCE
	fprintf(fp, "NPC_DIST\t%.2f\n", m_Config.fNpcDist);
#endif
#ifdef ENABLE_HIDE_NAME_BY_DISTANCE
	fprintf(fp, "TEXT_DIST\t%.2f\n", m_Config.fTextDist);
#endif
#ifdef ENABLE_HIDE_SHOPNAME_BY_DISTANCE
	fprintf(fp, "SHOPTEXT_DIST\t%.2f\n", m_Config.fShopTextDist);
#endif
#ifdef ENABLE_HIDE_PC_OUTLINE
	fprintf(fp, "PC_OUTLINE				%d\n", m_Config.bPcOutline);
#endif
#ifdef ENABLE_HIDE_NPC_OUTLINE
	fprintf(fp, "NPC_OUTLINE				%d\n", m_Config.bNpcOutline);
#endif
#ifdef ENABLE_HIDE_NPC
	fprintf(fp, "HIDE_PETS				%d\n", m_Config.bHidePets);
	fprintf(fp, "HIDE_GROWTH_PETS		%d\n", m_Config.bHideGrowthPets);
	fprintf(fp, "HIDE_MOUNTS			%d\n", m_Config.bHideMounts);
#endif
#ifdef ENABLE_MODELS_HIDE_SYSTEM
	fprintf(fp, "HIDE_PETS				%d\n", m_Config.bHidePets);
	fprintf(fp, "HIDE_MOUNTS			%d\n", m_Config.bHideMounts);
#ifdef ENABLE_BUFFI_HIDE_SYSTEM
	fprintf(fp, "HIDE_BUFFI				%d\n", m_Config.bHideBuffi);
#endif
#endif
#ifdef ENABLE_HIDE_COSTUME_SYSTEM
	fprintf(fp, "HIDE_BODY_COSTUME				%d\n", m_Config.bHideBodyCostume);
	fprintf(fp, "HIDE_HAIR_COSTUME				%d\n", m_Config.bHideHairCostume);
	fprintf(fp, "HIDE_ACCE_COSTUME				%d\n", m_Config.bHideAcceCostume);
	fprintf(fp, "HIDE_WEAPON_COSTUME			%d\n", m_Config.bHideWeaponCostume);
	fprintf(fp, "HIDE_AURA_COSTUME				%d\n", m_Config.bHideAuraCostume);
	fprintf(fp, "HIDE_BODY_EFFECT				%d\n", m_Config.bHideBodyEffect);
	fprintf(fp, "HIDE_WEAPON_EFFECT				%d\n", m_Config.bHideWeaponEffect);
#endif

#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
	fprintf(fp, "NIGHT_MODE_ON\t\t\t%d\n", m_Config.bNightMode);
	fprintf(fp, "SNOW_MODE_ON\t\t\t%d\n", m_Config.bSnowMode);
	fprintf(fp, "SNOW_TEXTURE_MODE\t\t%d\n", m_Config.bSnowTextureMode);
#endif

	fprintf(fp, "USE_DEFAULT_IME		%d\n", m_Config.bUseDefaultIME);
#if defined(__BL_HIDE_EFFECT__)
	fprintf(fp, "BUFF_EFFECT		%d\n", m_Config.bBuffEffect);
	fprintf(fp, "SKILL_EFFECT		%d\n", m_Config.bSkillEffect);
#endif
	fprintf(fp, "SOFTWARE_TILING		%d\n", m_Config.bSoftwareTiling);
	fprintf(fp, "SHADOW_LEVEL			%d\n", m_Config.iShadowLevel);
	fprintf(fp, "\n");

	fclose(fp);
	return true;
}

bool CPythonSystem::LoadInterfaceStatus()
{
	FILE * File;
	File = fopen("interface.cfg", "rb");

	if (!File)
		return false;

	fread(m_WindowStatus, 1, sizeof(TWindowStatus) * WINDOW_MAX_NUM, File);
	fclose(File);
	return true;
}

void CPythonSystem::SaveInterfaceStatus()
{
	if (!m_poInterfaceHandler)
		return;

	PyCallClassMemberFunc(m_poInterfaceHandler, "OnSaveInterfaceStatus", Py_BuildValue("()"));

	FILE * File;

	File = fopen("interface.cfg", "wb");

	if (!File)
	{
		TraceError("Cannot open interface.cfg");
		return;
	}

	fwrite(m_WindowStatus, 1, sizeof(TWindowStatus) * WINDOW_MAX_NUM, File);
	fclose(File);
}

bool CPythonSystem::isInterfaceConfig()
{
	return m_isInterfaceConfig;
}

const CPythonSystem::TWindowStatus & CPythonSystem::GetWindowStatusReference(int iIndex)
{
	return m_WindowStatus[iIndex];
}

void CPythonSystem::ApplyConfig()
{
	if (m_OldConfig.gamma != m_Config.gamma)
	{
		float val = 1.0f;

		switch (m_Config.gamma)
		{
			case 0: val = 0.4f;	break;
			case 1: val = 0.7f; break;
			case 2: val = 1.0f; break;
			case 3: val = 1.2f; break;
			case 4: val = 1.4f; break;
		}

		CPythonGraphic::Instance().SetGamma(val);
	}

	if (m_OldConfig.is_software_cursor != m_Config.is_software_cursor)
	{
		if (m_Config.is_software_cursor)
			CPythonApplication::Instance().SetCursorMode(CPythonApplication::CURSOR_MODE_SOFTWARE);
		else
			CPythonApplication::Instance().SetCursorMode(CPythonApplication::CURSOR_MODE_HARDWARE);
	}

	m_OldConfig = m_Config;

	ChangeSystem();
}

void CPythonSystem::ChangeSystem()
{
	// Shadow
	/*
	if (m_Config.is_shadow)
		CScreen::SetShadowFlag(true);
	else
		CScreen::SetShadowFlag(false);
	*/
	CSoundManager& rkSndMgr = CSoundManager::Instance();
	/*
	float fMusicVolume;
	if (0 == m_Config.music_volume)
		fMusicVolume = 0.0f;
	else
		fMusicVolume= (float)pow(10.0f, (-1.0f + (float)m_Config.music_volume / 5.0f));
		*/
	rkSndMgr.SetMusicVolume(m_Config.music_volume);

	/*
	float fVoiceVolume;
	if (0 == m_Config.voice_volume)
		fVoiceVolume = 0.0f;
	else
		fVoiceVolume = (float)pow(10.0f, (-1.0f + (float)m_Config.voice_volume / 5.0f));
	*/
	rkSndMgr.SetSoundVolumeGrade(m_Config.voice_volume);

#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
	CPythonBackground& rkBG = CPythonBackground::Instance();

	rkBG.SetNightModeOption(m_Config.bNightMode);
	rkBG.SetSnowModeOption(m_Config.bSnowMode);
	rkBG.SetSnowTextureModeOption(m_Config.bSnowTextureMode);
#endif
}

void CPythonSystem::Clear()
{
	SetInterfaceHandler(NULL);
}

CPythonSystem::CPythonSystem()
{
	memset(&m_Config, 0, sizeof(TConfig));

	m_poInterfaceHandler = NULL;

	SetDefaultConfig();

	LoadConfig();

	ChangeSystem();

	if (LoadInterfaceStatus())
		m_isInterfaceConfig = true;
	else
		m_isInterfaceConfig = false;
}

CPythonSystem::~CPythonSystem()
{
	assert(m_poInterfaceHandler==NULL && "CPythonSystem MUST CLEAR!");
}

#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
void CPythonSystem::SetNightModeOption(bool bEnable)
{
	m_Config.bNightMode = bEnable;
}

bool CPythonSystem::GetNightModeOption() const
{
	return m_Config.bNightMode;
}

void CPythonSystem::SetSnowModeOption(bool bEnable)
{
	m_Config.bSnowMode = bEnable;
}

bool CPythonSystem::GetSnowModeOption() const
{
	return m_Config.bSnowMode;
}

void CPythonSystem::SetSnowTextureModeOption(bool bEnable)
{
	m_Config.bSnowTextureMode = bEnable;
}

bool CPythonSystem::GetSnowTextureModeOption() const
{
	return m_Config.bSnowTextureMode;
}
#endif

#if defined(__BL_PICK_FILTER__)
#include <fstream>

CPythonSystem::CPickUpFilter::CPickUpFilter()
{
	///// READ ////
	std::ifstream inputFile;
	inputFile.open(cPickUpFilterFileName, std::ios::binary);
	if (inputFile.is_open())
	{
		inputFile.read(reinterpret_cast<char*>(bPickFilter), sizeof(bool) * EPICKFILTER::EPICKFILTER_MAX);
		inputFile.read(reinterpret_cast<char*>(&bModeAll), sizeof(bool));

		inputFile.close();
	}
	else
	{
		///// SET DEFAULT ////
		std::fill(std::begin(bPickFilter), std::end(bPickFilter), true);
		bModeAll = false;
	}
}

CPythonSystem::CPickUpFilter::~CPickUpFilter()
{
	///// SAVE ////
	std::ofstream outputFile;
	outputFile.open(cPickUpFilterFileName, std::ios::binary);
	if (outputFile.is_open())
	{
		outputFile.write(reinterpret_cast<char*>(bPickFilter), sizeof(bool) * EPICKFILTER::EPICKFILTER_MAX);
		outputFile.write(reinterpret_cast<char*>(&bModeAll), sizeof(bool));
		outputFile.close();
	}
	else
	{
		Tracenf("CPickUpFilter::~CPickUpFilter() Cannot create a file for save settings.");
	}
}

void CPythonSystem::CPickUpFilter::SetFilter(size_t sIndex, bool b)
{
	if (sIndex >= EPICKFILTER::EPICKFILTER_MAX)
	{
		Tracenf("CPickUpFilter::SetFilter(Index=%d) : Out of range", sIndex);
		return;
	}

	bPickFilter[sIndex] = b;
}

void CPythonSystem::CPickUpFilter::SetModeAll(bool b)
{
	bModeAll = b;
}

bool CPythonSystem::CPickUpFilter::CanPickItem(DWORD dwIID)
{
	CItemData* pItemData;
	if (!CItemManager::Instance().GetItemDataPointer(CPythonItem::Instance().GetVirtualNumberOfGroundItem(dwIID), &pItemData))
	{
		Tracenf("CPickUpFilter::CanPickItem(dwIID=%d) : Non-exist item.", dwIID);
		return true;
	}

	if (CheckType(pItemData) == false)
		return false;

	return true;
}

bool CPythonSystem::CPickUpFilter::GetFilter(size_t sIndex) const
{
	if (sIndex >= EPICKFILTER::EPICKFILTER_MAX)
	{
		Tracenf("CPickUpFilter::GetFilter(Index=%d) : Out of range", sIndex);
		return false;
	}

	return bPickFilter[sIndex];
}

bool CPythonSystem::CPickUpFilter::IsModeAll() const
{
	return bModeAll;
}

bool CPythonSystem::CPickUpFilter::CheckType(const CItemData* pItem) const
{
	const BYTE bType = pItem->GetType();
	const BYTE bSubType = pItem->GetSubType();

	switch (bType)
	{
	case CItemData::EItemType::ITEM_TYPE_WEAPON:
		switch (bSubType)
		{
		case CItemData::EWeaponSubTypes::WEAPON_SWORD:
			return GetFilter(EPICKFILTER::SUB_WEAPON_SWORD);

		case CItemData::EWeaponSubTypes::WEAPON_DAGGER:
			return GetFilter(EPICKFILTER::SUB_WEAPON_DAGGER);

		case CItemData::EWeaponSubTypes::WEAPON_BOW:
			return GetFilter(EPICKFILTER::SUB_WEAPON_BOW);

		case CItemData::EWeaponSubTypes::WEAPON_TWO_HANDED:
			return GetFilter(EPICKFILTER::SUB_WEAPON_TWO_HANDED);

		case CItemData::EWeaponSubTypes::WEAPON_BELL:
			return GetFilter(EPICKFILTER::SUB_WEAPON_BELL);

		case CItemData::EWeaponSubTypes::WEAPON_FAN:
			return GetFilter(EPICKFILTER::SUB_WEAPON_FAN);

		case CItemData::EWeaponSubTypes::WEAPON_ARROW:
			return GetFilter(EPICKFILTER::SUB_WEAPON_ARROW);

		case CItemData::EWeaponSubTypes::WEAPON_CLAW:
			return GetFilter(EPICKFILTER::SUB_WEAPON_CLAW);
			/*case CItemData::EWeaponSubTypes::WEAPON_MOUNT_SPEAR:
				return GetFilter(EPICKFILTER::SUB_WEAPON_MOUNT_SPEAR);*/
		}
		break;

	case CItemData::EItemType::ITEM_TYPE_ARMOR:
		switch (bSubType)
		{
		case CItemData::EArmorSubTypes::ARMOR_BODY:
			return GetFilter(EPICKFILTER::SUB_ARMOR_BODY);

		case CItemData::EArmorSubTypes::ARMOR_HEAD:
			return GetFilter(EPICKFILTER::SUB_ARMOR_HEAD);

		case CItemData::EArmorSubTypes::ARMOR_SHIELD:
			return GetFilter(EPICKFILTER::SUB_ARMOR_SHIELD);

		case CItemData::EArmorSubTypes::ARMOR_WRIST:
			return GetFilter(EPICKFILTER::SUB_ARMOR_WRIST);

		case CItemData::EArmorSubTypes::ARMOR_FOOTS:
			return GetFilter(EPICKFILTER::SUB_ARMOR_FOOTS);

		case CItemData::EArmorSubTypes::ARMOR_NECK:
			return GetFilter(EPICKFILTER::SUB_ARMOR_NECK);

		case CItemData::EArmorSubTypes::ARMOR_EAR:
			return GetFilter(EPICKFILTER::SUB_ARMOR_EAR);
		}
		break;

	case CItemData::EItemType::ITEM_TYPE_METIN:
		return GetFilter(EPICKFILTER::TYPE_METIN);

	case CItemData::EItemType::ITEM_TYPE_SKILLBOOK:
		return GetFilter(EPICKFILTER::TYPE_SKILLBOOK);

	case CItemData::EItemType::ITEM_TYPE_GIFTBOX:
		return GetFilter(EPICKFILTER::TYPE_GIFTBOX);

	case CItemData::EItemType::ITEM_TYPE_BELT:
		return GetFilter(EPICKFILTER::TYPE_BELT);

	case CItemData::EItemType::ITEM_TYPE_POLYMORPH:
		return GetFilter(EPICKFILTER::TYPE_POLY);

	case CItemData::EItemType::ITEM_TYPE_RING:
		return GetFilter(EPICKFILTER::TYPE_RING);

	case CItemData::EItemType::ITEM_TYPE_USE:
		switch (bSubType)
		{
		case CItemData::EUseSubTypes::USE_POTION:
		case CItemData::EUseSubTypes::USE_ABILITY_UP:
		case CItemData::EUseSubTypes::USE_POTION_NODELAY:
		case CItemData::EUseSubTypes::USE_POTION_CONTINUE:
			return GetFilter(EPICKFILTER::SUB_POTION);
		}
		break;

	case CItemData::EItemType::ITEM_TYPE_MATERIAL:
		return GetFilter(EPICKFILTER::TYPE_MATERIAL);
	}

	return true;
}
#endif

#ifdef ENABLE_HIDE_EFFECTS_BY_DISTANCE
float CPythonSystem::GetEffectDistance()
{
	return m_Config.fEffectDist;
}

void CPythonSystem::SetEffectDistance(float fFlag)
{
	m_Config.fEffectDist = fMINMAX(c_fMinEffectDistance, fFlag, c_fMaxEffectDistance);
}
#endif

#ifdef ENABLE_HIDE_ENTITY_BY_DISTANCE
float CPythonSystem::GetEntityDistance()
{
	return m_Config.fNpcDist;
}

void CPythonSystem::SetEntityDistance(float fFlag)
{
	m_Config.fNpcDist = fMINMAX(c_fMinNpcDistance, fFlag, c_fMaxNpcDistance);
}
#endif

#ifdef ENABLE_HIDE_NAME_BY_DISTANCE
float CPythonSystem::GetTextDistance()
{
	return m_Config.fTextDist;
}

void CPythonSystem::SetTextDistance(float fFlag)
{
	m_Config.fTextDist = fMINMAX(c_fMinTextDistance, fFlag, c_fMaxTextDistance);
}
#endif

#ifdef ENABLE_HIDE_SHOPNAME_BY_DISTANCE
float CPythonSystem::GetShopTextDistance()
{
	return m_Config.fShopTextDist;
}

void CPythonSystem::SetShopTextDistance(float fFlag)
{
	m_Config.fShopTextDist = fMINMAX(c_fMinShopTextDistance, fFlag, c_fMaxShopTextDistance);
}
#endif

#ifdef ENABLE_HIDE_PC_OUTLINE
bool CPythonSystem::GetPcOutline()
{
	return m_Config.bPcOutline;
}
void CPythonSystem::SetPcOutline(bool fFlag)
{
	m_Config.bPcOutline = fFlag;
}
#endif

#ifdef ENABLE_HIDE_NPC_OUTLINE
bool CPythonSystem::GetNpcOutline()
{
	return m_Config.bNpcOutline;
}
void CPythonSystem::SetNpcOutline(bool fFlag)
{
	m_Config.bNpcOutline = fFlag;
}
#endif

#ifdef ENABLE_MAP_OBJECT_OPTIMIZATION
void CPythonSystem::SetObjectDistance(float fDist)
{
	m_Config.fobjectDist = fMINMAX(0.0f, fDist, 25600.0f);
}
#endif

