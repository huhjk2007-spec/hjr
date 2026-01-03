#pragma once

class CPythonSystem : public CSingleton<CPythonSystem>
{
	public:
		enum EWindow
		{
			WINDOW_STATUS,
			WINDOW_INVENTORY,
			WINDOW_ABILITY,
			WINDOW_SOCIETY,
			WINDOW_JOURNAL,
			WINDOW_COMMAND,

			WINDOW_QUICK,
			WINDOW_GAUGE,
			WINDOW_MINIMAP,
			WINDOW_CHAT,

			WINDOW_MAX_NUM,
		};

		enum
		{
			FREQUENCY_MAX_NUM  = 30,
			RESOLUTION_MAX_NUM = 100
		};

		enum {
			OPTION_WEATHER_GROUND,
			OPTION_WEATHER_SKY,
			OPTION_WEATHER_SNOW,
			OPTION_WEATHER_MAX
		};

		typedef struct SResolution
		{
			DWORD	width;
			DWORD	height;
			DWORD	bpp;		// bits per pixel (high-color = 16bpp, true-color = 32bpp)

			DWORD	frequency[20];
			BYTE	frequency_count;
		} TResolution;

		typedef struct SWindowStatus
		{
			int		isVisible;
			int		isMinimized;

			int		ixPosition;
			int		iyPosition;
			int		iHeight;
		} TWindowStatus;

		typedef struct SConfig
		{
			DWORD			width;
			DWORD			height;
			DWORD			bpp;
			DWORD			frequency;

			bool			is_software_cursor;
			bool			is_object_culling;
			int				iDistance;
			int				iShadowLevel;

			FLOAT			music_volume;
			BYTE			voice_volume;

			int				gamma;

			int				isSaveID;
			char			SaveID[20];

			bool			bWindowed;
			bool			bDecompressDDS;
			bool			bNoSoundCard;
			bool			bUseDefaultIME;
			BYTE			bSoftwareTiling;
			bool			bViewChat;
			bool			bAlwaysShowName;
			bool			bShowDamage;
			bool			bShowSalesText;
#if defined(__BL_HIDE_EFFECT__)
			bool			bBuffEffect;
			bool			bSkillEffect;
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
			bool			bShowMobAIFlag;
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBLEVEL)
			bool			bShowMobLevel;
#endif
#if defined(ENABLE_FOV_OPTION)
			float			fFOV;
#endif
#ifdef ENABLE_FOG_FIX
			bool			bFogMode;
#endif

#ifdef ENABLE_HIDE_NPC
			bool			bHidePets;
			bool			bHideGrowthPets;
			bool			bHideMounts;
#endif
#ifdef ENABLE_MODELS_HIDE_SYSTEM
			bool			bHidePets;
			bool			bHideMounts;
#ifdef ENABLE_BUFFI_HIDE_SYSTEM
			bool			bHideBuffi;
#endif
#endif
#ifdef ENABLE_MAP_OBJECT_OPTIMIZATION
			float			fobjectDist;
#endif
#ifdef ENABLE_HIDE_COSTUME_SYSTEM
			bool			bHideBodyCostume;
			bool			bHideHairCostume;
			bool			bHideAcceCostume;
			bool			bHideWeaponCostume;
			bool			bHideAuraCostume;
			bool			bHideBodyEffect;
			bool			bHideWeaponEffect;
#endif
#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
			bool			bNightMode;
			bool			bSnowMode;
			bool			bSnowTextureMode;
#endif
#ifdef ENABLE_HIDE_EFFECTS_BY_DISTANCE
			float 			fEffectDist;
#endif
#ifdef ENABLE_HIDE_ENTITY_BY_DISTANCE
			float 			fNpcDist;
#endif
#ifdef ENABLE_HIDE_NAME_BY_DISTANCE
			float 			fTextDist;
#endif
#ifdef ENABLE_HIDE_SHOPNAME_BY_DISTANCE
			float 			fShopTextDist;
#endif
#ifdef ENABLE_HIDE_PC_OUTLINE
			bool 			bPcOutline;
#endif
#ifdef ENABLE_HIDE_NPC_OUTLINE
			bool 			bNpcOutline;
#endif
			BYTE WeathersTable[OPTION_WEATHER_MAX];
		} TConfig;

	public:
		CPythonSystem();
		virtual ~CPythonSystem();

		void Clear();
		void SetInterfaceHandler(PyObject * poHandler);
		void DestroyInterfaceHandler();

		// Config
		void							SetDefaultConfig();
		bool							LoadConfig();
		bool							SaveConfig();
		void							ApplyConfig();
		void							SetConfig(TConfig * set_config);
		TConfig *						GetConfig();
		void							ChangeSystem();

		// Interface
		bool							LoadInterfaceStatus();
		void							SaveInterfaceStatus();
		bool							isInterfaceConfig();
		const TWindowStatus &			GetWindowStatusReference(int iIndex);

		DWORD							GetWidth();
		DWORD							GetHeight();
		DWORD							GetBPP();
		DWORD							GetFrequency();
		bool							IsSoftwareCursor();
		bool							IsWindowed();
		bool							IsViewChat();
		bool							IsAlwaysShowName();
		bool							IsShowDamage();
		bool							IsShowSalesText();
		bool							IsUseDefaultIME();
		bool							IsNoSoundCard();
		bool							IsAutoTiling();
		bool							IsSoftwareTiling();
		void							SetSoftwareTiling(bool isEnable);
		void							SetViewChatFlag(int iFlag);
		void							SetAlwaysShowNameFlag(int iFlag);
		void							SetShowDamageFlag(int iFlag);
		void							SetShowSalesTextFlag(int iFlag);
#if defined(__BL_HIDE_EFFECT__)
		bool							GetBLEffectOption(std::uint8_t idx);
		void							SetBLEffectOption(std::uint8_t idx, bool ret);
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
		bool							IsShowMobAIFlag();
		void							SetShowMobAIFlagFlag(int iFlag);
#endif
#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBLEVEL)
		bool							IsShowMobLevel();
		void							SetShowMobLevelFlag(int iFlag);
#endif

#if defined(ENABLE_FOV_OPTION)
		// FoV
		float							GetFOV();
		void							SetFOV(float fFlag);
#endif

#ifdef ENABLE_FOG_FIX
		// fog
		void							SetFogMode(int iFlag);
		bool							IsFogMode();
#endif

#ifdef ENABLE_HIDE_NPC
		bool							IsHidePets() { return m_Config.bHidePets; }
		void							SetHidePets(bool iFlag) { m_Config.bHidePets = iFlag; }

		bool							IsHideGrowthPets() { return m_Config.bHideGrowthPets; }
		void							SetHideGrowthPets(bool iFlag) { m_Config.bHideGrowthPets = iFlag; }

		bool							IsHideMounts() { return m_Config.bHideMounts; }
		void							SetHideMounts(bool iFlag) { m_Config.bHideMounts = iFlag; }
#endif

#ifdef ENABLE_MODELS_HIDE_SYSTEM
		bool							IsHidePets() { return m_Config.bHidePets; }
		void							SetHidePets(bool iFlag) { m_Config.bHidePets = iFlag; }
		bool							IsHideMounts() { return m_Config.bHideMounts; }
		void							SetHideMounts(bool iFlag) { m_Config.bHideMounts = iFlag; }
#ifdef ENABLE_BUFFI_HIDE_SYSTEM
		bool							IsHideBuffi() { return m_Config.bHideBuffi; }
		void							SetHideBuffi(bool iFlag) { m_Config.bHideBuffi = iFlag; }
#endif
#endif

#ifdef ENABLE_HIDE_COSTUME_SYSTEM
		bool							IsHideBodyCostume() { return m_Config.bHideBodyCostume; }
		void							SetHideBodyCostume(bool iFlag) { m_Config.bHideBodyCostume = iFlag; }

		bool							IsHideHairCostume() { return m_Config.bHideHairCostume; }
		void							SetHideHairCostume(bool iFlag) { m_Config.bHideHairCostume = iFlag; }

		bool							IsHideAcceCostume() { return m_Config.bHideAcceCostume; }
		void							SetHideAcceCostume(bool iFlag) { m_Config.bHideAcceCostume = iFlag; }

		bool							IsHideWeaponCostume() { return m_Config.bHideWeaponCostume; }
		void							SetHideWeaponCostume(bool iFlag) { m_Config.bHideWeaponCostume = iFlag; }

		bool							IsHideAuraCostume() { return m_Config.bHideAuraCostume; }
		void							SetHideAuraCostume(bool iFlag) { m_Config.bHideAuraCostume = iFlag; }

		bool							IsHideBodyEffect() { return m_Config.bHideBodyEffect; }
		void							SetHideBodyEffect(bool iFlag) { m_Config.bHideBodyEffect = iFlag; }

		bool							IsHideWeaponEffect() { return m_Config.bHideWeaponEffect; }
		void							SetHideWeaponEffect(bool iFlag) { m_Config.bHideWeaponEffect = iFlag; }

#endif

		// Window
		void							SaveWindowStatus(int iIndex, int iVisible, int iMinimized, int ix, int iy, int iHeight);

		// SaveID
		int								IsSaveID();
		const char *					GetSaveID();
		void							SetSaveID(int iValue, const char * c_szSaveID);

		/// Display
		void							GetDisplaySettings();

		int								GetResolutionCount();
		int								GetFrequencyCount(int index);
		bool							GetResolution(int index, OUT DWORD *width, OUT DWORD *height, OUT DWORD *bpp);
		bool							GetFrequency(int index, int freq_index, OUT DWORD *frequncy);
		int								GetResolutionIndex(DWORD width, DWORD height, DWORD bpp);
		int								GetFrequencyIndex(int res_index, DWORD frequency);
		bool							isViewCulling();

		// Sound
		float							GetMusicVolume();
		int								GetSoundVolume();
		void							SetMusicVolume(float fVolume);
		void							SetSoundVolumef(float fVolume);

		int								GetDistance();
		int								GetShadowLevel();
		void							SetShadowLevel(unsigned int level);

#if defined(__BL_ENVIRONMENT_EFFECT_OPTION__)
		void							SetNightModeOption(bool bEnable);
		bool							GetNightModeOption() const;

		void							SetSnowModeOption(bool bEnable);
		bool							GetSnowModeOption() const;

		void							SetSnowTextureModeOption(bool bEnable);
		bool							GetSnowTextureModeOption() const;
#endif

	protected:
		TResolution						m_ResolutionList[RESOLUTION_MAX_NUM];
		int								m_ResolutionCount;

		TConfig							m_Config;
		TConfig							m_OldConfig;

		bool							m_isInterfaceConfig;
		PyObject *						m_poInterfaceHandler;
		TWindowStatus					m_WindowStatus[WINDOW_MAX_NUM];

#if defined(__BL_PICK_FILTER__)
	public:
		class CPickUpFilter final
		{
			public:
				CPickUpFilter();
				~CPickUpFilter();

				void	SetFilter(size_t sIndex, bool b);
				void	SetModeAll(bool b);

				bool	CanPickItem(DWORD dwIID);

				bool	GetFilter(size_t sIndex) const;
				bool	IsModeAll() const;
			private:
				bool	CheckType(const CItemData* pItem) const;

				static constexpr const char* cPickUpFilterFileName = "UserData/pickup/PickUpFilter.dat";

			public:
				enum EPICKFILTER
				{
					/*WEAPON-SUB*/
					SUB_WEAPON_SWORD,
					SUB_WEAPON_DAGGER,
					SUB_WEAPON_BOW,
					SUB_WEAPON_TWO_HANDED,
					SUB_WEAPON_BELL,
					SUB_WEAPON_FAN,
					SUB_WEAPON_ARROW,
					SUB_WEAPON_CLAW,
					//SUB_WEAPON_MOUNT_SPEAR,
					/*WEAPON-SUB*/

					/*ARMOR-SUB*/
					SUB_ARMOR_BODY,
					SUB_ARMOR_HEAD,
					SUB_ARMOR_SHIELD,
					SUB_ARMOR_WRIST,
					SUB_ARMOR_FOOTS,
					SUB_ARMOR_NECK,
					SUB_ARMOR_EAR,
					/*ARMOR-SUB*/

					/*OTHER*/
					TYPE_METIN,
					TYPE_SKILLBOOK,
					TYPE_GIFTBOX,
					TYPE_BELT,
					TYPE_POLY,
					TYPE_RING,
					SUB_POTION,
					TYPE_MATERIAL,
					/*OTHER*/

					EPICKFILTER_MAX
				};

			private:
				bool bPickFilter[EPICKFILTER::EPICKFILTER_MAX];
				bool bModeAll;
		} TPickUpFilter;
#endif
#if defined(__ENABLE_EFFECT_HIDE__)
	public:
		void SetEffectOption(BYTE Type, bool bVisible) { DisableEffects[Type] = bVisible; };
		bool GetEffectOption(BYTE Type) const { return DisableEffects[Type]; };
		enum {
			EFFECT_OPTION_PLAYER,
			EFFECT_OPTION_MONSTER,
			EFFECT_OPTION_NPC,
			EFFECT_OPTION_ALL,
			EFFECT_OPTION_MAX
		};
	private:
		bool							DisableEffects[EFFECT_OPTION_MAX];
#endif
#if defined(__ENABLE_WEATHER_SYSTEM__)
	public:
		void SetWeatherOption(BYTE Type, int bVisible) { m_Config.WeathersTable[Type] = bVisible; };
		BYTE GetWeatherOption(BYTE Type) const { return m_Config.WeathersTable[Type]; };
#endif
#ifdef ENABLE_HIDE_EFFECTS_BY_DISTANCE
	public:
		float GetEffectDistance();
		void SetEffectDistance(const float c_fValue);
#endif
#ifdef ENABLE_HIDE_ENTITY_BY_DISTANCE
	public:
		float 	GetEntityDistance();
		void 	SetEntityDistance(float fFlag);
#endif
#ifdef ENABLE_HIDE_NAME_BY_DISTANCE
	public:
		float 	GetTextDistance();
		void 	SetTextDistance(float fFlag);
#endif
#ifdef ENABLE_HIDE_SHOPNAME_BY_DISTANCE
	public:
		float 	GetShopTextDistance();
		void 	SetShopTextDistance(float fFlag);
#endif
#ifdef ENABLE_HIDE_PC_OUTLINE
	public:
		bool 	GetPcOutline();
		void 	SetPcOutline(bool fFlag);
#endif

#ifdef ENABLE_HIDE_NPC_OUTLINE
	public:
		bool 	GetNpcOutline();
		void 	SetNpcOutline(bool fFlag);
#endif
#ifdef ENABLE_MAP_OBJECT_OPTIMIZATION
	public:
		float							GetObjectDistance() { return m_Config.fobjectDist; }
		void							SetObjectDistance(float fDist);
#endif
};
//martysama0134's 2022
