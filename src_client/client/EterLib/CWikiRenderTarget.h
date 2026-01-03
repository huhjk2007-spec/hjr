#pragma once

#include <cstdint>
#include <memory>
#include "GrpWikiRenderTargetTexture.h"

class CInstanceBase;
class CGraphicImageInstance;

class CWikiRenderTarget
{
	using TCharacterInstanceMap = std::map<DWORD, CInstanceBase*>;
	
	public:
		CWikiRenderTarget(DWORD width, DWORD height);
		virtual ~CWikiRenderTarget();
	
	public:
		void		SetVisibility(bool flag) { m_visible = flag; }
		
		void		CreateTextures() const;
		void		ReleaseTextures() const;

#if defined(__BL_CLIP_MASK__)
		void		RenderTexture(RECT* pClipRect) const;
#else
		void		RenderTexture() const;
#endif
		
		void		SetRenderingRect(RECT* rect) const;
		void		SetRenderingBox(RECT* renderBox) const;

		bool 		CreateBackground(DWORD width, DWORD height);
		void 		RenderBackground() const;
		
		void		SelectModel(DWORD model_vnum);
		void		UpdateModel();
		void		DeformModel() const;
		void		RenderModel() const;
		
		void		SetWeapon(DWORD dwVnum);
		void		SetArmor(DWORD vnum);
		void		SetHair(DWORD vnum);
#ifdef ENABLE_AURA_COSTUME_SYSTEM
		void		SetAuraModel(DWORD vnum);
#endif
#ifdef ENABLE_ACCE_COSTUME_SYSTEM
		void		SetAcceModel(DWORD vnum);
#endif

#ifdef ENABLE_EFFECT_SYSTEM
		void	SetArmorEffect(DWORD dwArmorEffect);
		void	SetWeaponEffect(DWORD dwWeaponEffect);
#endif

		void		SetModelV3Eye(float x, float y, float z);
		void		SetModelV3Target(float x, float y, float z);
	
	private:
		std::unique_ptr<CInstanceBase>						m_pModel;
		std::unique_ptr<CGraphicWikiRenderTargetTexture>	m_renderTargetTexture;
		float												m_modelRotation;
		bool												m_visible;
		std::unique_ptr<CGraphicImageInstance> m_background;
		D3DXVECTOR3											m_v3Eye;
		D3DXVECTOR3											m_v3Target;
		D3DXVECTOR3											m_v3Up;
};
