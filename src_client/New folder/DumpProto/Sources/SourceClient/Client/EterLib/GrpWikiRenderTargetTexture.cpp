#include "StdAfx.h"

#ifdef ENABLE_WIKI
#include "../EterBase/Stl.h"
#include "../EterBase/Utils.h"
#include "StateManager.h"
#include "GrpWikiRenderTargetTexture.h"

CGraphicWikiRenderTargetTexture::~CGraphicWikiRenderTargetTexture() { Reset(); }
CGraphicWikiRenderTargetTexture::CGraphicWikiRenderTargetTexture() :
															m_d3dFormat{D3DFMT_UNKNOWN},
															m_depthStencilFormat{D3DFMT_UNKNOWN}
{
	Initialize();
	
	memset(&m_renderRect, 0, sizeof(m_renderRect));
	memset(&m_renderBox, 0, sizeof(m_renderBox));
}

/*----------------------------
--------PUBLIC CLASS FUNCTIONS
-----------------------------*/

bool CGraphicWikiRenderTargetTexture::Create(const int width, const int height, const D3DFORMAT texFormat, const D3DFORMAT depthFormat)
{
	Reset();
	
	m_height = height;
	m_width = width;
	
	if (!CreateRenderTexture(width, height, texFormat))
		return false;
	
	if (!CreateRenderDepthStencil(width, height, depthFormat))
		return false;
	
	return true;
}

void CGraphicWikiRenderTargetTexture::CreateTextures()
{
	if (CreateRenderTexture(m_width, m_height, m_d3dFormat))
		CreateRenderDepthStencil(m_width, m_height, m_depthStencilFormat);
}

bool CGraphicWikiRenderTargetTexture::CreateRenderTexture(const int width, const int height, const D3DFORMAT format)
{
	m_d3dFormat = format;
	
	if (FAILED(ms_lpd3dDevice->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET, m_d3dFormat, D3DPOOL_DEFAULT, &m_lpd3dRenderTexture)))
		return false;
	
	if (FAILED(m_lpd3dRenderTexture->GetSurfaceLevel(0, &m_lpd3dRenderTargetSurface)))
		return false;
	
	return true;
}

void CGraphicWikiRenderTargetTexture::ReleaseTextures()
{
	SAFE_RELEASE(m_lpd3dRenderTexture);
	SAFE_RELEASE(m_lpd3dRenderTargetSurface);
	SAFE_RELEASE(m_lpd3dDepthSurface);
	SAFE_RELEASE(m_lpd3dDepthSurface);
	SAFE_RELEASE(m_lpd3dOriginalRenderTarget);
	SAFE_RELEASE(m_lpd3dOldDepthBufferSurface);
	
	memset(&m_renderRect, 0, sizeof(m_renderRect));
	memset(&m_renderBox, 0, sizeof(m_renderBox));
}

LPDIRECT3DTEXTURE8 CGraphicWikiRenderTargetTexture::GetD3DRenderTargetTexture() const
{
	return m_lpd3dRenderTexture;
}

bool CGraphicWikiRenderTargetTexture::CreateRenderDepthStencil(const int width, const int height, const D3DFORMAT format)
{
	m_depthStencilFormat = format;
	
	return (ms_lpd3dDevice->CreateDepthStencilSurface(width, height, m_depthStencilFormat, D3DMULTISAMPLE_NONE, &m_lpd3dDepthSurface)) == D3D_OK;
}

void CGraphicWikiRenderTargetTexture::SetRenderTarget()
{
	ms_lpd3dDevice->GetRenderTarget(&m_lpd3dOriginalRenderTarget);
	ms_lpd3dDevice->GetDepthStencilSurface(&m_lpd3dOldDepthBufferSurface);
	ms_lpd3dDevice->SetRenderTarget(m_lpd3dRenderTargetSurface, m_lpd3dDepthSurface);
}

void CGraphicWikiRenderTargetTexture::ResetRenderTarget()
{
	ms_lpd3dDevice->SetRenderTarget(m_lpd3dOriginalRenderTarget, m_lpd3dOldDepthBufferSurface);
	
	SAFE_RELEASE(m_lpd3dOriginalRenderTarget);
	SAFE_RELEASE(m_lpd3dOldDepthBufferSurface);
}

void CGraphicWikiRenderTargetTexture::SetRenderingRect(RECT* rect)
{
	m_renderRect = *rect;
}

RECT* CGraphicWikiRenderTargetTexture::GetRenderingRect()
{
	return &m_renderRect;
}

void CGraphicWikiRenderTargetTexture::SetRenderingBox(RECT* renderBox)
{
	m_renderBox = *renderBox;
}

RECT* CGraphicWikiRenderTargetTexture::GetRenderingBox()
{
	return &m_renderBox;
}

void CGraphicWikiRenderTargetTexture::Clear()
{
	ms_lpd3dDevice->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, D3DCOLOR_ARGB(0, 0, 0, 0), 1.0f, 0);
}

#if defined(__BL_CLIP_MASK__)
void CGraphicWikiRenderTargetTexture::Render(RECT* pClipRect) const
#else
void CGraphicWikiRenderTargetTexture::Render() const
#endif
{
#if defined(__BL_CLIP_MASK__)
	float sx = m_renderRect.left - 0.5f;
	float sy = m_renderRect.top - 0.5f;
	float ex = m_renderRect.right - 0.5f;
	float ey = m_renderRect.bottom - 0.5f;

	float eu = 1.0f;
	float ev = 1.0f;
	float su = 0.0f;
	float sv = 0.0f;

	if (pClipRect)
	{
		const float width = ex - sx;
		const float height = ey - sy;
		const float uDiff = eu - su;
		const float vDiff = ev - sv;

		if (ex < pClipRect->left)
			return;

		if (ey < pClipRect->top)
			return;

		if (sx > pClipRect->right)
			return;

		if (sy > pClipRect->bottom)
			return;

		if (sx < pClipRect->left)
		{
			su += (pClipRect->left - sx) / width * uDiff;
			sx = pClipRect->left;
		}

		if (sy < pClipRect->top)
		{
			sv += (pClipRect->top - sy) / height * vDiff;
			sy = pClipRect->top;
		}

		if (ex > pClipRect->right)
		{
			eu -= (ex - pClipRect->right) / width * uDiff;
			ex = pClipRect->right;
		}

		if (ey > pClipRect->bottom)
		{
			ev -= (ey - pClipRect->bottom) / height * vDiff;
			ey = pClipRect->bottom;
		}
	}

	TPDTVertex vertices[4];

	vertices[0].position = TPosition(sx, sy, 0.0f);
	vertices[0].texCoord = TTextureCoordinate(su, sv);
	vertices[0].diffuse = 0xffffffff;

	vertices[1].position = TPosition(ex, sy, 0.0f);
	vertices[1].texCoord = TTextureCoordinate(eu, sv);
	vertices[1].diffuse = 0xffffffff;

	vertices[2].position = TPosition(sx, ey, 0.0f);
	vertices[2].texCoord = TTextureCoordinate(su, ev);
	vertices[2].diffuse = 0xffffffff;

	vertices[3].position = TPosition(ex, ey, 0.0f);
	vertices[3].texCoord = TTextureCoordinate(eu, ev);
	vertices[3].diffuse = 0xffffffff;
#else
	TPDTVertex vertices[4];

	vertices[0].position = TPosition(m_renderRect.left - 0.5f, m_renderRect.top - 0.5f, 0.0f);
	vertices[0].texCoord = TTextureCoordinate(0.0f, 0.0f);
	vertices[0].diffuse = 0xffffffff;

	vertices[1].position = TPosition(m_renderRect.right - 0.5f, m_renderRect.top - 0.5f, 0.0f);
	vertices[1].texCoord = TTextureCoordinate(1.0f, 0.0f);
	vertices[1].diffuse = 0xffffffff;

	vertices[2].position = TPosition(m_renderRect.left - 0.5f, m_renderRect.bottom - 0.5f, 0.0f);
	vertices[2].texCoord = TTextureCoordinate(0.0f, 1.0f);
	vertices[2].diffuse = 0xffffffff;

	vertices[3].position = TPosition(m_renderRect.right - 0.5f, m_renderRect.bottom - 0.5f, 0.0f);
	vertices[3].texCoord = TTextureCoordinate(1.0f, 1.0f);
	vertices[3].diffuse = 0xffffffff;
#endif
	
	if (SetPDTStream(vertices, 4))
	{
		CGraphicBase::SetDefaultIndexBuffer(CGraphicBase::DEFAULT_IB_FILL_RECT);
		
		STATEMANAGER.SetTexture(0, GetD3DRenderTargetTexture());
		STATEMANAGER.SetTexture(1, NULL);
		STATEMANAGER.SetVertexShader(D3DFVF_XYZ | D3DFVF_TEX1 | D3DFVF_DIFFUSE);
		STATEMANAGER.DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
	}
}

/*----------------------------
------PROTECTED CLASS FUNCTIONS
-----------------------------*/

void CGraphicWikiRenderTargetTexture::Reset()
{
	Destroy();
	ReleaseTextures();
	
	m_d3dFormat = D3DFMT_UNKNOWN;
	m_depthStencilFormat = D3DFMT_UNKNOWN;
}
#endif
