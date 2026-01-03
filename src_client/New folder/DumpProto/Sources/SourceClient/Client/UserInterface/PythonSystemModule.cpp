#include "StdAfx.h"
#include "PythonSystem.h"

PyObject * systemGetWidth(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().GetWidth());
}

PyObject * systemGetHeight(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().GetHeight());
}

PyObject * systemSetInterfaceHandler(PyObject* poSelf, PyObject* poArgs)
{
	PyObject* poHandler;
	if (!PyTuple_GetObject(poArgs, 0, &poHandler))
		return Py_BuildException();

	CPythonSystem::Instance().SetInterfaceHandler(poHandler);
	return Py_BuildNone();
}

PyObject * systemDestroyInterfaceHandler(PyObject* poSelf, PyObject* poArgs)
{
	CPythonSystem::Instance().DestroyInterfaceHandler();
	return Py_BuildNone();
}

PyObject * systemReserveResource(PyObject* poSelf, PyObject* poArgs)
{
	std::set<std::string> ResourceSet;
	CResourceManager::Instance().PushBackgroundLoadingSet(ResourceSet);
	return Py_BuildNone();
}

PyObject * systemisInterfaceConfig(PyObject* poSelf, PyObject* poArgs)
{
	int isInterfaceConfig = CPythonSystem::Instance().isInterfaceConfig();
	return Py_BuildValue("i", isInterfaceConfig);
}

PyObject * systemSaveWindowStatus(PyObject* poSelf, PyObject* poArgs)
{
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iIndex))
		return Py_BuildException();

	int iVisible;
	if (!PyTuple_GetInteger(poArgs, 1, &iVisible))
		return Py_BuildException();

	int iMinimized;
	if (!PyTuple_GetInteger(poArgs, 2, &iMinimized))
		return Py_BuildException();

	int ix;
	if (!PyTuple_GetInteger(poArgs, 3, &ix))
		return Py_BuildException();

	int iy;
	if (!PyTuple_GetInteger(poArgs, 4, &iy))
		return Py_BuildException();

	int iHeight;
	if (!PyTuple_GetInteger(poArgs, 5, &iHeight))
		return Py_BuildException();

	CPythonSystem::Instance().SaveWindowStatus(iIndex, iVisible, iMinimized, ix, iy, iHeight);
	return Py_BuildNone();
}

PyObject * systemGetWindowStatus(PyObject* poSelf, PyObject* poArgs)
{
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iIndex))
		return Py_BuildException();

	const CPythonSystem::TWindowStatus & c_rWindowStatus = CPythonSystem::Instance().GetWindowStatusReference(iIndex);
	return Py_BuildValue("iiiii", c_rWindowStatus.isVisible,
								  c_rWindowStatus.isMinimized,
								  c_rWindowStatus.ixPosition,
								  c_rWindowStatus.iyPosition,
								  c_rWindowStatus.iHeight);
}

PyObject * systemGetConfig(PyObject * poSelf, PyObject * poArgs)
{
	CPythonSystem::TConfig *tmp = CPythonSystem::Instance().GetConfig();

	int iRes = CPythonSystem::Instance().GetResolutionIndex(tmp->width, tmp->height, tmp->bpp);
	int iFrequency = CPythonSystem::Instance().GetFrequencyIndex(iRes, tmp->frequency);

	return Py_BuildValue("iiiiiiii",  iRes,
									  iFrequency,
									  tmp->is_software_cursor,
									  tmp->is_object_culling,
									  tmp->music_volume,
									  tmp->voice_volume,
									  tmp->gamma,
									  tmp->iDistance);
}

PyObject * systemSetSaveID(PyObject * poSelf, PyObject * poArgs)
{
	int iValue;
	if (!PyTuple_GetInteger(poArgs, 0, &iValue))
		return Py_BuildException();

	char * szSaveID;
	if (!PyTuple_GetString(poArgs, 1, &szSaveID))
		return Py_BuildException();

	CPythonSystem::Instance().SetSaveID(iValue, szSaveID);
	return Py_BuildNone();
}

PyObject * systemisSaveID(PyObject * poSelf, PyObject * poArgs)
{
	int value = CPythonSystem::Instance().IsSaveID();
	return Py_BuildValue("i", value);
}

PyObject * systemGetSaveID(PyObject * poSelf, PyObject * poArgs)
{
	const char * c_szSaveID = CPythonSystem::Instance().GetSaveID();
	return Py_BuildValue("s", c_szSaveID);
}

PyObject * systemGetMusicVolume(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("f", CPythonSystem::Instance().GetMusicVolume());
}

PyObject * systemGetSoundVolume(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().GetSoundVolume());
}

PyObject * systemSetMusicVolume(PyObject * poSelf, PyObject * poArgs)
{
	float fVolume;
	if (!PyTuple_GetFloat(poArgs, 0, &fVolume))
		return Py_BuildException();

	CPythonSystem::Instance().SetMusicVolume(fVolume);
	return Py_BuildNone();
}

PyObject * systemSetSoundVolumef(PyObject * poSelf, PyObject * poArgs)
{
	float fVolume;
	if (!PyTuple_GetFloat(poArgs, 0, &fVolume))
		return Py_BuildException();

	CPythonSystem::Instance().SetSoundVolumef(fVolume);
	return Py_BuildNone();
}

PyObject * systemIsSoftwareCursor(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsSoftwareCursor());
}

PyObject * systemSetViewChatFlag(PyObject * poSelf, PyObject * poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetViewChatFlag(iFlag);

	return Py_BuildNone();
}

PyObject * systemIsViewChat(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsViewChat());
}

PyObject * systemSetAlwaysShowNameFlag(PyObject * poSelf, PyObject * poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetAlwaysShowNameFlag(iFlag);

	return Py_BuildNone();
}

PyObject * systemSetShowDamageFlag(PyObject * poSelf, PyObject * poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetShowDamageFlag(iFlag);

	return Py_BuildNone();
}

PyObject * systemSetShowSalesTextFlag(PyObject * poSelf, PyObject * poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetShowSalesTextFlag(iFlag);

	return Py_BuildNone();
}

#ifdef WJ_SHOW_MOB_INFO
#include "PythonCharacterManager.h"
#include "PythonNonPlayer.h"
#include "PythonSystem.h"
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
PyObject * systemIsShowMobAIFlag(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsShowMobAIFlag());
}
PyObject * systemSetShowMobAIFlag(PyObject * poSelf, PyObject * poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetShowMobAIFlagFlag(iFlag);

	const std::string Encoding = CPythonCharacterManager::Instance().GetFindEncoding(ENCODE_FIND_CODE);
	for (CPythonCharacterManager::CharacterIterator it=CPythonCharacterManager::Instance().CharacterInstanceBegin(Encoding), ti=CPythonCharacterManager::Instance().CharacterInstanceEnd();
			it!=ti;
			++it)
	{
		CInstanceBase * pkInst = *it;
		if (pkInst && pkInst->IsEnemy() || pkInst->IsStone())
			pkInst->MobInfoAiFlagRefresh();
	}
	return Py_BuildNone();
}
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBLEVEL)
PyObject * systemIsShowMobLevel(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsShowMobLevel());
}
PyObject * systemSetShowMobLevel(PyObject * poSelf, PyObject * poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetShowMobLevelFlag(iFlag);

	const std::string Encoding = CPythonCharacterManager::Instance().GetFindEncoding(ENCODE_FIND_CODE);
	for (CPythonCharacterManager::CharacterIterator it=CPythonCharacterManager::Instance().CharacterInstanceBegin(Encoding), ti=CPythonCharacterManager::Instance().CharacterInstanceEnd();
			it!=ti;
			++it)
	{
		CInstanceBase * pkInst = *it;
		if (pkInst && pkInst->IsEnemy() || pkInst->IsStone())
			pkInst->MobInfoLevelRefresh();
	}
	return Py_BuildNone();
}
#endif
#endif

PyObject * systemIsAlwaysShowName(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsAlwaysShowName());
}

PyObject * systemIsShowDamage(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsShowDamage());
}

PyObject * systemIsShowSalesText(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsShowSalesText());
}

PyObject * systemSetConfig(PyObject * poSelf, PyObject * poArgs)
{
	int res_index;
	int width;
	int height;
	int bpp;
	int frequency_index;
	int frequency;
	int software_cursor;
	int shadow;
	int object_culling;
	int music_volume;
	int voice_volume;
	int gamma;
	int distance;

	if (!PyTuple_GetInteger(poArgs, 0, &res_index))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 1, &frequency_index))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 2, &software_cursor))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 3, &shadow))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 4, &object_culling))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 5, &music_volume))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 6, &voice_volume))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 7, &gamma))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 8, &distance))
		return Py_BuildException();

	if (!CPythonSystem::Instance().GetResolution(res_index, (DWORD *) &width, (DWORD *) &height, (DWORD *) &bpp))
		return Py_BuildNone();

	if (!CPythonSystem::Instance().GetFrequency(res_index,frequency_index, (DWORD *) &frequency))
		return Py_BuildNone();

	CPythonSystem::TConfig tmp;

	memcpy(&tmp, CPythonSystem::Instance().GetConfig(), sizeof(tmp));

	tmp.width				= width;
	tmp.height				= height;
	tmp.bpp					= bpp;
	tmp.frequency			= frequency;
	tmp.is_software_cursor	= software_cursor ? true : false;
	tmp.is_object_culling	= object_culling ? true : false;
	tmp.music_volume		= (char) music_volume;
	tmp.voice_volume		= (char) voice_volume;
	tmp.gamma				= gamma;
	tmp.iDistance			= distance;

	CPythonSystem::Instance().SetConfig(&tmp);
	return Py_BuildNone();
}

PyObject * systemApplyConfig(PyObject * poSelf, PyObject * poArgs)
{
	CPythonSystem::Instance().ApplyConfig();
	return Py_BuildNone();
}

PyObject * systemSaveConfig(PyObject * poSelf, PyObject * poArgs)
{
	int ret = CPythonSystem::Instance().SaveConfig();
	return Py_BuildValue("i", ret);
}

PyObject * systemGetResolutionCount(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().GetResolutionCount());
}

PyObject * systemGetFrequencyCount(PyObject * poSelf, PyObject * poArgs)
{
	int	index;

	if (!PyTuple_GetInteger(poArgs, 0, &index))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonSystem::Instance().GetFrequencyCount(index));
}

PyObject * systemGetResolution(PyObject * poSelf, PyObject * poArgs)
{
	int	index;
	DWORD width = 0, height = 0, bpp = 0;

	if (!PyTuple_GetInteger(poArgs, 0, &index))
		return Py_BuildException();

	CPythonSystem::Instance().GetResolution(index, &width, &height, &bpp);
	return Py_BuildValue("iii", width, height, bpp);
}

PyObject * systemGetCurrentResolution(PyObject * poSelf, PyObject *poArgs)
{
	CPythonSystem::TConfig *tmp = CPythonSystem::Instance().GetConfig();
	return Py_BuildValue("iii", tmp->width, tmp->height, tmp->bpp);
}

PyObject * systemGetFrequency(PyObject * poSelf, PyObject * poArgs)
{
	int	index, frequency_index;
	DWORD frequency = 0;

	if (!PyTuple_GetInteger(poArgs, 0, &index))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 1, &frequency_index))
		return Py_BuildException();

	CPythonSystem::Instance().GetFrequency(index, frequency_index, &frequency);
	return Py_BuildValue("i", frequency);
}

PyObject * systemGetShadowLevel(PyObject * poSelf, PyObject * poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().GetShadowLevel());
}

PyObject * systemSetShadowLevel(PyObject * poSelf, PyObject * poArgs)
{
	int level;

	if (!PyTuple_GetInteger(poArgs, 0, &level))
		return Py_BuildException();

	if (level > 0)
		CPythonSystem::Instance().SetShadowLevel(level);

	return Py_BuildNone();
}

#if defined(ENABLE_FOV_OPTION)
PyObject* systemSetFOV(PyObject* poSelf, PyObject* poArgs)
{
	float fValue;
	if (!PyTuple_GetFloat(poArgs, 0, &fValue))
		return Py_BuildException();

	CPythonSystem::Instance().SetFOV(fValue);
	return Py_BuildNone();
}

PyObject* systemGetFOV(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("f", CPythonSystem::Instance().GetFOV());
}
#endif

#ifdef ENABLE_FOG_FIX
PyObject* systemSetFogMode(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetFogMode(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsFogMode(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsFogMode());
}
#endif

#if defined(__BL_PICK_FILTER__)
PyObject* systemSetPickUpFilter(PyObject* poSelf, PyObject* poArgs)
{
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iIndex))
		return Py_BuildException();

	const bool bFilter = CPythonSystem::Instance().TPickUpFilter.GetFilter(iIndex);
	CPythonSystem::Instance().TPickUpFilter.SetFilter(iIndex, !bFilter);

	return Py_BuildNone();
}

PyObject* systemGetPickUpFilter(PyObject* poSelf, PyObject* poArgs)
{
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iIndex))
		return Py_BuildException();

	const bool bFilter = CPythonSystem::Instance().TPickUpFilter.GetFilter(iIndex);

	return Py_BuildValue("i", bFilter);
}

PyObject* systemSetPickUpFilterModeAll(PyObject* poSelf, PyObject* poArgs)
{
	bool bAll;
	if (!PyTuple_GetBoolean(poArgs, 0, &bAll))
		return Py_BuildException();

	CPythonSystem::Instance().TPickUpFilter.SetModeAll(bAll);

	return Py_BuildNone();
}

PyObject* systemGetPickUpFilterModeAll(PyObject* poSelf, PyObject* poArgs)
{
	const bool bAll = CPythonSystem::Instance().TPickUpFilter.IsModeAll();

	return Py_BuildValue("i", bAll);
}
#endif

#ifdef ENABLE_HIDE_NPC
PyObject* systemSetHidePets(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHidePets(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHidePets(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHidePets());
}

PyObject* systemSetHideGrowthPets(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideGrowthPets(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHideGrowthPets(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideGrowthPets());
}

PyObject* systemSetHideMounts(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideMounts(iFlag);

	return Py_BuildNone();
}
PyObject* systemIsHideMounts(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideMounts());
}
#endif

#ifdef ENABLE_HIDE_COSTUME_SYSTEM
PyObject* systemSetHideBodyCostume(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideBodyCostume(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHideBodyCostume(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideBodyCostume());
}

PyObject* systemSetHideHairCostume(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideHairCostume(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHideHairCostume(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideHairCostume());
}

PyObject* systemSetHideAcceCostume(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideAcceCostume(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHideAcceCostume(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideAcceCostume());
}

PyObject* systemSetHideWeaponCostume(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideWeaponCostume(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHideWeaponCostume(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideWeaponCostume());
}

PyObject* systemSetHideAuraCostume(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideAuraCostume(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHideAuraCostume(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideAuraCostume());
}

PyObject* systemSetHideBodyEffect(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideBodyEffect(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHideBodyEffect(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideBodyEffect());
}

PyObject* systemSetHideWeaponEffect(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideWeaponEffect(iFlag);

	return Py_BuildNone();
}

PyObject* systemIsHideWeaponEffect(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideWeaponEffect());
}
#endif

#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
PyObject* systemSetNightModeOption(PyObject* poSelf, PyObject* poArgs)
{
	bool bEnable;
	if (!PyTuple_GetBoolean(poArgs, 0, &bEnable))
		return Py_BuildException();

	CPythonSystem::Instance().SetNightModeOption(bEnable);
	return Py_BuildNone();
}

PyObject* systemGetNightModeOption(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().GetNightModeOption());
}

PyObject* systemSetSnowModeOption(PyObject* poSelf, PyObject* poArgs)
{
	bool bEnable;
	if (!PyTuple_GetBoolean(poArgs, 0, &bEnable))
		return Py_BuildException();

	CPythonSystem::Instance().SetSnowModeOption(bEnable);
	return Py_BuildNone();
}

PyObject* systemGetSnowModeOption(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().GetSnowModeOption());
}

PyObject* systemSetSnowTextureModeOption(PyObject* poSelf, PyObject* poArgs)
{
	bool bEnable;
	if (!PyTuple_GetBoolean(poArgs, 0, &bEnable))
		return Py_BuildException();

	CPythonSystem::Instance().SetSnowTextureModeOption(bEnable);
	return Py_BuildNone();
}

PyObject* systemGetSnowTextureModeOption(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().GetSnowTextureModeOption());
}
#endif

#if defined(__BL_HIDE_EFFECT__)
PyObject* systemGetBLEffectOption(PyObject* poSelf, PyObject* poArgs)
{
	std::uint8_t idx;
	if (!PyTuple_GetInteger(poArgs, 0, &idx))
		return Py_BuildException();

	return Py_BuildValue("b", CPythonSystem::Instance().GetBLEffectOption(idx));
}

PyObject* systemSetBLEffectOption(PyObject* poSelf, PyObject* poArgs)
{
	std::uint8_t idx; bool ret;
	if (!PyTuple_GetInteger(poArgs, 0, &idx) || !PyTuple_GetBoolean(poArgs, 1, &ret))
		return Py_BuildException();

	CPythonSystem::Instance().SetBLEffectOption(idx, ret);
	return Py_BuildNone();
}
#endif

#ifdef __ENABLE_WEATHER_SYSTEM__
PyObject* systemGetWeatherOption(PyObject* poSelf, PyObject* poArgs)
{
	BYTE idx;
	if (!PyTuple_GetByte(poArgs, 0, &idx))
		return Py_BuildException();


	return Py_BuildValue("i", CPythonSystem::Instance().GetWeatherOption(idx));
}

PyObject* systemSetWeatherOption(PyObject* poSelf, PyObject* poArgs)
{
	int idx; 
	if (!PyTuple_GetInteger(poArgs, 0, &idx))
		return Py_BuildException();

	int ret;
	if (!PyTuple_GetInteger(poArgs, 1, &ret))
		return Py_BuildException();

	CPythonSystem::Instance().SetWeatherOption(idx, ret);
	return Py_BuildNone();
}
#endif

#if defined(__ENABLE_EFFECT_HIDE__)
PyObject* systemGetEffectOption(PyObject* poSelf, PyObject* poArgs)
{
	int idx;
	if (!PyTuple_GetInteger(poArgs, 0, &idx))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonSystem::Instance().GetEffectOption(idx));
}

PyObject* systemSetEffectOption(PyObject* poSelf, PyObject* poArgs)
{
	int idx; 
	if (!PyTuple_GetInteger(poArgs, 0, &idx))
		return Py_BuildException();

	int ret;
	if (!PyTuple_GetInteger(poArgs, 1, &ret))
		return Py_BuildException();

	CPythonSystem::Instance().SetEffectOption(idx, ret);
	return Py_BuildNone();
}
#endif

#ifdef ENABLE_HIDE_EFFECTS_BY_DISTANCE
PyObject* systemSetEffectDistance(PyObject* poSelf, PyObject* poArgs)
{
	float fValue;
	if (!PyTuple_GetFloat(poArgs, 0, &fValue))
		return Py_BuildException();

	CPythonSystem::Instance().SetEffectDistance(fValue);
	return Py_BuildNone();
}

PyObject* systemGetEffectDistance(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("f", CPythonSystem::Instance().GetEffectDistance());
}
#endif

#ifdef ENABLE_HIDE_ENTITY_BY_DISTANCE
PyObject* systemSetEntityDistance(PyObject* poSelf, PyObject* poArgs)
{
	float fValue;
	if (!PyTuple_GetFloat(poArgs, 0, &fValue))
		return Py_BuildException();

	CPythonSystem::Instance().SetEntityDistance(fValue);
	return Py_BuildNone();
}

PyObject* systemGetEntityDistance(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("f", CPythonSystem::Instance().GetEntityDistance());
}
#endif

#ifdef ENABLE_HIDE_NAME_BY_DISTANCE
PyObject* systemSetTextDistance(PyObject* poSelf, PyObject* poArgs)
{
	float fValue;
	if (!PyTuple_GetFloat(poArgs, 0, &fValue))
		return Py_BuildException();

	CPythonSystem::Instance().SetTextDistance(fValue);
	return Py_BuildNone();
}

PyObject* systemGetTextDistance(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("f", CPythonSystem::Instance().GetTextDistance());
}
#endif

#ifdef ENABLE_HIDE_SHOPNAME_BY_DISTANCE
PyObject* systemSetShopTextDistance(PyObject* poSelf, PyObject* poArgs)
{
	float fValue;
	if (!PyTuple_GetFloat(poArgs, 0, &fValue))
		return Py_BuildException();

	CPythonSystem::Instance().SetShopTextDistance(fValue);
	return Py_BuildNone();
}

PyObject* systemGetShopTextDistance(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("f", CPythonSystem::Instance().GetShopTextDistance());
}
#endif

#ifdef ENABLE_HIDE_PC_OUTLINE
PyObject* systemSetPcOutline(PyObject* poSelf, PyObject* poArgs)
{
	bool bAll;
	if (!PyTuple_GetBoolean(poArgs, 0, &bAll))
		return Py_BuildException();

	CPythonSystem::Instance().SetPcOutline(bAll);

	return Py_BuildNone();
}

PyObject* systemGetPcOutline(PyObject* poSelf, PyObject* poArgs)
{
	const bool bAll = CPythonSystem::Instance().GetPcOutline();
	return Py_BuildValue("i", bAll);
}
#endif

#ifdef ENABLE_HIDE_NPC_OUTLINE
PyObject* systemSetNpcOutline(PyObject* poSelf, PyObject* poArgs)
{
	bool bAll;
	if (!PyTuple_GetBoolean(poArgs, 0, &bAll))
		return Py_BuildException();

	CPythonSystem::Instance().SetNpcOutline(bAll);

	return Py_BuildNone();
}

PyObject* systemGetNpcOutline(PyObject* poSelf, PyObject* poArgs)
{
	const bool bAll = CPythonSystem::Instance().GetNpcOutline();
	return Py_BuildValue("i", bAll);
}
#endif

#ifdef ENABLE_MODELS_HIDE_SYSTEM
PyObject* systemSetHidePets(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHidePets(iFlag);

	return Py_BuildNone();
}
PyObject* systemIsHidePets(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHidePets());
}
PyObject* systemSetHideMounts(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideMounts(iFlag);

	return Py_BuildNone();
}
PyObject* systemIsHideMounts(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideMounts());
}
#ifdef ENABLE_BUFFI_HIDE_SYSTEM
PyObject* systemSetHideBuffi(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	CPythonSystem::Instance().SetHideBuffi(iFlag);

	return Py_BuildNone();
}
PyObject* systemIsHideBuffi(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonSystem::Instance().IsHideBuffi());
}
#endif
#endif

#ifdef ENABLE_MAP_OBJECT_OPTIMIZATION
PyObject* systemSetMapObjectDistance(PyObject* poSelf, PyObject* poArgs)
{
	float fValue;
	if (!PyTuple_GetFloat(poArgs, 0, &fValue))
		return Py_BuildException();
	CPythonSystem::Instance().SetObjectDistance(fValue);
	return Py_BuildNone();
}
PyObject* systemGetMapObjectDistance(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("f", CPythonSystem::Instance().GetObjectDistance());
}
#endif

void initsystemSetting()
{
	static PyMethodDef s_methods[] =
	{
		{ "GetWidth",					systemGetWidth,					METH_VARARGS },
		{ "GetHeight",					systemGetHeight,				METH_VARARGS },

		{ "SetInterfaceHandler",		systemSetInterfaceHandler,		METH_VARARGS },
		{ "DestroyInterfaceHandler",	systemDestroyInterfaceHandler,	METH_VARARGS },
		{ "ReserveResource",			systemReserveResource,			METH_VARARGS },

		{ "isInterfaceConfig",			systemisInterfaceConfig,		METH_VARARGS },
		{ "SaveWindowStatus",			systemSaveWindowStatus,			METH_VARARGS },
		{ "GetWindowStatus",			systemGetWindowStatus,			METH_VARARGS },

		{ "GetResolutionCount",			systemGetResolutionCount,		METH_VARARGS },
		{ "GetFrequencyCount",			systemGetFrequencyCount,		METH_VARARGS },

		{ "GetCurrentResolution",		systemGetCurrentResolution,		METH_VARARGS },

		{ "GetResolution",				systemGetResolution,			METH_VARARGS },
		{ "GetFrequency",				systemGetFrequency,				METH_VARARGS },

		{ "ApplyConfig",				systemApplyConfig,				METH_VARARGS },
		{ "SetConfig",					systemSetConfig,				METH_VARARGS },
		{ "SaveConfig",					systemSaveConfig,				METH_VARARGS },
		{ "GetConfig",					systemGetConfig,				METH_VARARGS },

		{ "SetSaveID",					systemSetSaveID,				METH_VARARGS },
		{ "isSaveID",					systemisSaveID,					METH_VARARGS },
		{ "GetSaveID",					systemGetSaveID,				METH_VARARGS },

		{ "GetMusicVolume",				systemGetMusicVolume,			METH_VARARGS },
		{ "GetSoundVolume",				systemGetSoundVolume,			METH_VARARGS },

		{ "SetMusicVolume",				systemSetMusicVolume,			METH_VARARGS },
		{ "SetSoundVolumef",			systemSetSoundVolumef,			METH_VARARGS },
		{ "IsSoftwareCursor",			systemIsSoftwareCursor,			METH_VARARGS },

		{ "SetViewChatFlag",			systemSetViewChatFlag,			METH_VARARGS },
		{ "IsViewChat",					systemIsViewChat,				METH_VARARGS },

		{ "SetAlwaysShowNameFlag",		systemSetAlwaysShowNameFlag,	METH_VARARGS },
		{ "IsAlwaysShowName",			systemIsAlwaysShowName,			METH_VARARGS },

		{ "SetShowDamageFlag",			systemSetShowDamageFlag,		METH_VARARGS },
		{ "IsShowDamage",				systemIsShowDamage,				METH_VARARGS },

		{ "SetShowSalesTextFlag",		systemSetShowSalesTextFlag,		METH_VARARGS },
		{ "IsShowSalesText",			systemIsShowSalesText,			METH_VARARGS },

#if defined(__BL_HIDE_EFFECT__)
		{ "SetBLEffectOption",			systemSetBLEffectOption,		METH_VARARGS },
		{ "GetBLEffectOption",			systemGetBLEffectOption,		METH_VARARGS },
#endif

		{ "GetShadowLevel",				systemGetShadowLevel,			METH_VARARGS },
		{ "SetShadowLevel",				systemSetShadowLevel,			METH_VARARGS },

#ifdef WJ_SHOW_MOB_INFO
		{ "IsShowMobAIFlag",			systemIsShowMobAIFlag,			METH_VARARGS },
		{ "SetShowMobAIFlag",			systemSetShowMobAIFlag,			METH_VARARGS },

		{ "IsShowMobLevel",				systemIsShowMobLevel,			METH_VARARGS },
		{ "SetShowMobLevel",			systemSetShowMobLevel,			METH_VARARGS },
#endif

#if defined(ENABLE_FOV_OPTION)
		{ "SetFOV",						systemSetFOV,					METH_VARARGS },
		{ "GetFOV",						systemGetFOV,					METH_VARARGS },
#endif

#ifdef ENABLE_FOG_FIX
		{ "SetFogMode",					systemSetFogMode,				METH_VARARGS },
		{ "IsFogMode",					systemIsFogMode,				METH_VARARGS },
#endif

#if defined(__BL_PICK_FILTER__)
		{ "SetPickUpFilter",			systemSetPickUpFilter,			METH_VARARGS },
		{ "GetPickUpFilter",			systemGetPickUpFilter,			METH_VARARGS },

		{ "SetPickUpFilterModeAll",		systemSetPickUpFilterModeAll,	METH_VARARGS },
		{ "GetPickUpFilterModeAll",		systemGetPickUpFilterModeAll,	METH_VARARGS },
#endif

#ifdef ENABLE_MODELS_HIDE_SYSTEM
		{ "SetHidePets",				systemSetHidePets,				METH_VARARGS },
		{ "IsHidePets",					systemIsHidePets,				METH_VARARGS },
		{ "SetHideMounts",				systemSetHideMounts,			METH_VARARGS },
		{ "IsHideMounts",				systemIsHideMounts,				METH_VARARGS },
#ifdef ENABLE_BUFFI_HIDE_SYSTEM
		{ "SetHideBuffi",				systemSetHideBuffi,				METH_VARARGS },
		{ "IsHideBuffi",				systemIsHideBuffi,				METH_VARARGS },
#endif
#endif

#ifdef ENABLE_HIDE_COSTUME_SYSTEM
		{ "SetHideBodyCostume",			systemSetHideBodyCostume,		METH_VARARGS },
		{ "IsHideBodyCostume",			systemIsHideBodyCostume,		METH_VARARGS },

		{ "SetHideHairCostume",			systemSetHideHairCostume,		METH_VARARGS },
		{ "IsHideHairCostume",			systemIsHideHairCostume,		METH_VARARGS },

		{ "SetHideAcceCostume",			systemSetHideAcceCostume,		METH_VARARGS },
		{ "IsHideAcceCostume",			systemIsHideAcceCostume,		METH_VARARGS },

		{ "SetHideWeaponCostume",		systemSetHideWeaponCostume,		METH_VARARGS },
		{ "IsHideWeaponCostume",		systemIsHideWeaponCostume,		METH_VARARGS },

		{ "SetHideAuraCostume",			systemSetHideAuraCostume,		METH_VARARGS },
		{ "IsHideAuraCostume",			systemIsHideAuraCostume,		METH_VARARGS },

		{ "SetHideBodyEffect",			systemSetHideBodyEffect,		METH_VARARGS },
		{ "IsHideBodyEffect",			systemIsHideBodyEffect,			METH_VARARGS },

		{ "SetHideWeaponEffect",		systemSetHideWeaponEffect,		METH_VARARGS },
		{ "IsHideWeaponEffect",			systemIsHideWeaponEffect,		METH_VARARGS },
#endif

#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
		{ "SetNightModeOption",			systemSetNightModeOption,		METH_VARARGS },
		{ "GetNightModeOption",			systemGetNightModeOption,		METH_VARARGS },
		{ "SetSnowModeOption",			systemSetSnowModeOption,		METH_VARARGS },
		{ "GetSnowModeOption",			systemGetSnowModeOption,		METH_VARARGS },
		{ "SetSnowTextureModeOption",	systemSetSnowTextureModeOption,	METH_VARARGS },
		{ "GetSnowTextureModeOption",	systemGetSnowTextureModeOption,	METH_VARARGS },
#endif
#if defined(__ENABLE_EFFECT_HIDE__)
		{ "SetEffectOption",			systemSetEffectOption,		METH_VARARGS },
		{ "GetEffectOption",			systemGetEffectOption,		METH_VARARGS },
#endif
#ifdef __ENABLE_WEATHER_SYSTEM__
		{ "SetWeatherOption",			systemSetWeatherOption,		METH_VARARGS },
		{ "GetWeatherOption",			systemGetWeatherOption,		METH_VARARGS },
#endif
#ifdef ENABLE_HIDE_EFFECTS_BY_DISTANCE
		{ "SetEffectDistance",	systemSetEffectDistance,                METH_VARARGS },
		{ "GetEffectDistance",	systemGetEffectDistance,                METH_VARARGS },
#endif
#ifdef ENABLE_HIDE_ENTITY_BY_DISTANCE
		{ "SetEntityDistance",	systemSetEntityDistance,                METH_VARARGS },
		{ "GetEntityDistance",	systemGetEntityDistance,                METH_VARARGS },
#endif
#ifdef ENABLE_HIDE_NAME_BY_DISTANCE
		{ "SetTextDistance",	systemSetTextDistance,                METH_VARARGS },
		{ "GetTextDistance",	systemGetTextDistance,                METH_VARARGS },
#endif
#ifdef ENABLE_HIDE_SHOPNAME_BY_DISTANCE
		{ "SetShopTextDistance",	systemSetShopTextDistance,                METH_VARARGS },
		{ "GetShopTextDistance",	systemGetShopTextDistance,                METH_VARARGS },
#endif
#ifdef ENABLE_HIDE_PC_OUTLINE
		{ "SetPcOutline", systemSetPcOutline, METH_VARARGS },
		{ "GetPcOutline", systemGetPcOutline, METH_VARARGS },
#endif
#ifdef ENABLE_HIDE_NPC_OUTLINE
		{ "SetNpcOutline", systemSetNpcOutline, METH_VARARGS },
		{ "GetNpcOutline", systemGetNpcOutline, METH_VARARGS },
#endif
#ifdef ENABLE_MAP_OBJECT_OPTIMIZATION
		{ "SetMapObjectDistance",	systemSetMapObjectDistance,                METH_VARARGS },
		{ "GetMapObjectDistance",	systemGetMapObjectDistance,                METH_VARARGS },
#endif
		{ NULL,							NULL,							NULL }
	};

	PyObject * poModule = Py_InitModule("systemSetting", s_methods);

	PyModule_AddIntConstant(poModule, "WINDOW_STATUS",		CPythonSystem::WINDOW_STATUS);
	PyModule_AddIntConstant(poModule, "WINDOW_INVENTORY",	CPythonSystem::WINDOW_INVENTORY);
	PyModule_AddIntConstant(poModule, "WINDOW_ABILITY",		CPythonSystem::WINDOW_ABILITY);
	PyModule_AddIntConstant(poModule, "WINDOW_SOCIETY",		CPythonSystem::WINDOW_SOCIETY);
	PyModule_AddIntConstant(poModule, "WINDOW_JOURNAL",		CPythonSystem::WINDOW_JOURNAL);
	PyModule_AddIntConstant(poModule, "WINDOW_COMMAND",		CPythonSystem::WINDOW_COMMAND);

	PyModule_AddIntConstant(poModule, "WINDOW_QUICK",		CPythonSystem::WINDOW_QUICK);
	PyModule_AddIntConstant(poModule, "WINDOW_GAUGE",		CPythonSystem::WINDOW_GAUGE);
	PyModule_AddIntConstant(poModule, "WINDOW_MINIMAP",		CPythonSystem::WINDOW_MINIMAP);
	PyModule_AddIntConstant(poModule, "WINDOW_CHAT",		CPythonSystem::WINDOW_CHAT);

#if defined(__BL_PICK_FILTER__)
	PyModule_AddIntConstant(poModule, "PICKUP_FILTER_COUNT", CPythonSystem::CPickUpFilter::EPICKFILTER::EPICKFILTER_MAX);
#endif

}
//martysama0134's 2022
