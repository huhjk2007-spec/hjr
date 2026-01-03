#pragma once

#include "GrpImage.h"
#include "GrpIndexBuffer.h"
#include "GrpVertexBufferDynamic.h"
#include "Pool.h"

class CGraphicImageInstance
{
	public:
		static DWORD Type();
		BOOL IsType(DWORD dwType);

	public:
		CGraphicImageInstance();
		virtual ~CGraphicImageInstance();

		void Destroy();

#if defined(__BL_CLIP_MASK__)
		void Render(RECT* pClipRect = NULL);
#else
		void Render();
#endif

		void SetDiffuseColor(float fr, float fg, float fb, float fa);
		void SetPosition(float fx, float fy);
		#if defined(ENABLE_RENDER_TARGET) || defined(ENABLE_MOVING_UI_CLASS)
		void SetScale(float fx, float fy);
		#endif

		void SetImagePointer(CGraphicImage* pImage);
		void ReloadImagePointer(CGraphicImage* pImage);
		bool IsEmpty() const;

		int GetWidth();
		int GetHeight();

#ifdef ENABLE_MOVING_UI_CLASS
		void SetScale(D3DXVECTOR2 v2Scale);
		const D3DXVECTOR2& GetScale() const;
		void SetScalePercent(BYTE byPercent);
		void SetScalePivotCenter(bool bScalePivotCenter);
#endif
		CGraphicTexture * GetTexturePointer();
		const CGraphicTexture &	GetTextureReference() const;
		CGraphicImage * GetGraphicImagePointer();

		bool operator == (const CGraphicImageInstance & rhs) const;
#if defined(ENABLE_HIGHLIGHT_NEW_ITEM)
		D3DXCOLOR& GetDiffuseColor() { return m_DiffuseColor; };
#endif
#ifdef ENABLE_ALPHA_GUI
		D3DXCOLOR GetPixelColor(int x, int y);
#endif
		void RenderCoolTime(float fCoolTime, bool bIsInverse);

	protected:
		void Initialize();

		virtual void OnRenderCoolTime(float fCoolTime, bool bIsInverse);

#if defined(__BL_CLIP_MASK__)
		virtual void OnRender(RECT* pClipRect);
#else
		virtual void OnRender();
#endif
		virtual void OnSetImagePointer();

		virtual BOOL OnIsType(DWORD dwType);

	protected:
		D3DXCOLOR m_DiffuseColor;
		D3DXVECTOR2 m_v2Position;
#if defined(ENABLE_RENDER_TARGET) || defined(ENABLE_MOVING_UI_CLASS)
		D3DXVECTOR2 m_v2Scale;
#endif

#ifdef ENABLE_MOVING_UI_CLASS
		bool m_bScalePivotCenter;
#endif

		CGraphicImage::TRef m_roImage;

	public:
		static void CreateSystem(UINT uCapacity);
		static void DestroySystem();

		static CGraphicImageInstance* New();
		static void Delete(CGraphicImageInstance* pkImgInst);

		static CDynamicPool<CGraphicImageInstance>		ms_kPool;

	public:
		void LeftRightReverse();
	protected:
		bool m_bLeftRightReverse;

};
//martysama0134's 2022
