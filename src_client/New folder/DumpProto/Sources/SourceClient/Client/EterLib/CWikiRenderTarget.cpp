#include "StdAfx.h"

#ifdef ENABLE_WIKI
#include "../EterLib/Camera.h"
#include "../EterLib/CWikiRenderTargetManager.h"
#include "../EterPythonLib/PythonGraphic.h"
#include "../EterBase/CRC32.h"
#include "../GameLib/GameType.h"
#include "../GameLib/MapType.h"
#include "../GameLib/ItemData.h"
#include "../GameLib/ActorInstance.h"
#include "../UserInterface/InstanceBase.h"

#include "ResourceManager.h"
#include "CWikiRenderTarget.h"

CWikiRenderTarget::~CWikiRenderTarget() {}
CWikiRenderTarget::CWikiRenderTarget(const DWORD width, const DWORD height) :
																		m_renderTargetTexture(nullptr),
																		m_pModel(nullptr),
																		m_background(nullptr),
																		m_modelRotation(0),
																		m_visible(false),
																		m_v3Eye(0.0f, 0.0f, 0.0f),
																		m_v3Target(0.0f, 0.0f, 0.0f),
																		m_v3Up(0.0f, 0.0f, 1.0f)
{
	auto pTex = new CGraphicWikiRenderTargetTexture;
	
	if (!pTex->Create(width, height, D3DFMT_X8R8G8B8, D3DFMT_D16)) {
		TraceError("CWikiRenderTarget::CWikiRenderTarget: Could not create CGraphicRenderTargetTexture %dx%d", width, height);
		delete pTex;
		
		throw std::runtime_error("CWikiRenderTarget::CWikiRenderTarget: Could not create CGraphicRenderTargetTexture");
	}
	
	m_renderTargetTexture = std::unique_ptr<CGraphicWikiRenderTargetTexture>(pTex);
}

/*----------------------------
--------PUBLIC CLASS FUNCTIONS
-----------------------------*/

void CWikiRenderTarget::CreateTextures() const
{
	if (!m_renderTargetTexture)
		return;
	
	m_renderTargetTexture->CreateTextures();
}

void CWikiRenderTarget::ReleaseTextures() const
{
	if (!m_renderTargetTexture)
		return;
	
	m_renderTargetTexture->ReleaseTextures();
}
#if defined(__BL_CLIP_MASK__)
void CWikiRenderTarget::RenderTexture(RECT* pClipRect) const
#else
void CWikiRenderTarget::RenderTexture() const
#endif
{
	if (!m_renderTargetTexture)
		return;
	
	m_renderTargetTexture->Render(pClipRect);
}

void CWikiRenderTarget::SetRenderingRect(RECT* rect) const
{
	if (!m_renderTargetTexture)
		return;
	
	m_renderTargetTexture->SetRenderingRect(rect);
}

void CWikiRenderTarget::SetRenderingBox(RECT* renderBox) const
{
	if (!m_renderTargetTexture)
		return;
	
	m_renderTargetTexture->SetRenderingBox(renderBox);
}

bool CWikiRenderTarget::CreateBackground(const DWORD width, const DWORD height)
{
	if (m_background)
		return false;

	m_background = std::make_unique<CGraphicImageInstance>();
	
	const auto graphic_image = dynamic_cast<CGraphicImage*>(CResourceManager::instance().GetResourcePointer("d:/ymir work/ui/game/monster_card/model_view_bg.sub"));
	if (!graphic_image)
	{
		m_background.reset();
		return false;
	}

	m_background->SetImagePointer(graphic_image);
	m_background->SetScale(static_cast<float>(width) / graphic_image->GetWidth(), static_cast<float>(height) / graphic_image->GetHeight());
	return true;
}


void CWikiRenderTarget::RenderBackground() const
{
	if (!m_visible)
		return;

	if (!m_background)
		return;

	auto& rectRender = *m_renderTargetTexture->GetRenderingRect();
	m_renderTargetTexture->SetRenderTarget();

	CGraphicWikiRenderTargetTexture::Clear();
	CPythonGraphic::Instance().SetInterfaceRenderState();
	// BUG-FIX//
	/*const auto width = static_cast<float>(rectRender.right - rectRender.left);
	const auto height = static_cast<float>(rectRender.bottom - rectRender.top);

	CPythonGraphic::Instance().SetViewport(0.0f, 0.0f, width, height);*/

	m_background->Render();
	m_renderTargetTexture->ResetRenderTarget();
	//CPythonGraphic::Instance().RestoreViewport();
}

void CWikiRenderTarget::SelectModel(const DWORD model_vnum)
{
	CInstanceBase::SCreateData kCreateData{};
	
	kCreateData.m_bType = CActorInstance::TYPE_PC;
	kCreateData.m_dwRace = model_vnum;
	
	auto model = std::make_unique<CInstanceBase>();
	if (!model->Create(kCreateData))
	{
		if (m_pModel)
			m_pModel.reset();
		return;
	}
	
	m_pModel = std::move(model);
	m_pModel->NEW_SetPixelPosition(TPixelPosition(0,0,0));
	m_pModel->GetGraphicThingInstancePtr()->ClearAttachingEffect();
	m_pModel->Refresh(CRaceMotionData::NAME_WAIT, true);
	m_pModel->SetLoopMotion(CRaceMotionData::NAME_WAIT);
	m_pModel->SetRotation(0.0f);
	
	float fTargetHeight = 110.0f;
	
	m_v3Eye.x = 0.0f;
	m_v3Eye.y = -1000.0f;
	m_v3Eye.z = 600.0f;
	
	m_v3Target.x = 0.0f;
	m_v3Target.y = 0.0f;
	m_v3Target.z = 95.0f;
	
	if (model_vnum > (NRaceData::JOB_MAX_NUM * 2))
	{
		auto ptrGraphicInstance = m_pModel->GetGraphicThingInstancePtr();
		if (ptrGraphicInstance) {
			float fRaceHeight = ptrGraphicInstance->GetHeight();
			fTargetHeight = fRaceHeight / 2.0f;
			
			m_v3Eye.y = -(fRaceHeight * 8.9f);
			m_v3Eye.z = 0.0f;
			
			m_v3Target.z = fRaceHeight/2.0f;
		}
	}
	
	auto& camera_manager = CCameraManager::instance();
	camera_manager.SetCurrentCamera(CCameraManager::INGAME_WIKI_CAMERA);
	camera_manager.GetCurrentCamera()->SetTargetHeight(fTargetHeight);
	camera_manager.ResetToPreviousCamera();
	
	m_modelRotation = 0.0f;
}

void CWikiRenderTarget::UpdateModel()
{
	if (!m_visible || !m_pModel)
		return;
	
	if (m_modelRotation < 360.0f)
		m_modelRotation += 1.0f;
	else
		m_modelRotation = 0.0f;
	
	m_pModel->SetRotation(m_modelRotation);
	m_pModel->Transform();
	m_pModel->GetGraphicThingInstanceRef().RotationProcess();
}

void CWikiRenderTarget::DeformModel() const
{
	if (!m_visible)
		return;

	if (m_pModel)
		m_pModel->Deform();
}

void CWikiRenderTarget::RenderModel() const
{
	if (!m_visible)
		return;
	
	auto& python_graphic = CPythonGraphic::Instance();
	auto& camera_manager = CCameraManager::instance();
	auto& state_manager = CStateManager::Instance();
	auto& rectRender = *m_renderTargetTexture->GetRenderingRect();
	
	if (!m_pModel)
		return;
	
	m_renderTargetTexture->SetRenderTarget();
	if (!m_background)
	{
		m_renderTargetTexture->Clear();
	}

	python_graphic.ClearDepthBuffer();
	
	const auto fov = python_graphic.GetFOV();
	const auto aspect = python_graphic.GetAspect();
	const auto near_y = python_graphic.GetNear();
	const auto far_y = python_graphic.GetFar();
	
	const auto width = static_cast<float>(rectRender.right - rectRender.left);
	const auto height = static_cast<float>(rectRender.bottom - rectRender.top);
	
	state_manager.SetRenderState(D3DRS_FOGENABLE, FALSE);
	
	python_graphic.SetViewport(0.0f, 0.0f, width, height);
	python_graphic.PushState();
	
	camera_manager.SetCurrentCamera(CCameraManager::INGAME_WIKI_CAMERA);
	if (!camera_manager.GetCurrentCamera()->IsDraging())
		camera_manager.GetCurrentCamera()->SetViewParams(m_v3Eye, m_v3Target, m_v3Up);
	
	python_graphic.UpdateViewMatrix();
	python_graphic.SetPerspective(10.0f, width / height, 100.0f, 15000.0f);
	
	m_pModel->Render();
	m_pModel->GetGraphicThingInstanceRef().RenderAllAttachingEffect();
	
	camera_manager.ResetToPreviousCamera();
	
	python_graphic.RestoreViewport();
	python_graphic.PopState();
	python_graphic.SetPerspective(fov, aspect, near_y, far_y);
	
	m_renderTargetTexture->ResetRenderTarget();
	
	state_manager.SetRenderState(D3DRS_FOGENABLE, FALSE);
}

void CWikiRenderTarget::SetArmor(DWORD vnum)
{
	if (!m_pModel)
		return;
	
	m_pModel->ChangeArmor(vnum);
}

void CWikiRenderTarget::SetWeapon(DWORD vnum)
{
	if (!m_pModel)
		return;
	
	m_pModel->ChangeWeapon(vnum);
}

void CWikiRenderTarget::SetHair(DWORD vnum)
{
	if (!m_pModel)
		return;
	
	m_pModel->ChangeHair(vnum);
}

#ifdef ENABLE_AURA_COSTUME_SYSTEM
void CWikiRenderTarget::SetAuraModel(DWORD vnum)
{
	if (!m_pModel)
		return;

	m_pModel->ChangeAura(vnum);
}
#endif

#ifdef ENABLE_ACCE_COSTUME_SYSTEM
void CWikiRenderTarget::SetAcceModel(DWORD vnum)
{
	if (!m_pModel)
		return;

	m_pModel->ChangeAcce(vnum);
}
#endif

#ifdef ENABLE_EFFECT_SYSTEM
void CWikiRenderTarget::SetArmorEffect(DWORD dwArmorEffect)
{
	if (!m_pModel)
		return;

	m_pModel->SetSpecialArmorEffect(dwArmorEffect);
}

void CWikiRenderTarget::SetWeaponEffect(DWORD dwWeaponEffect)
{
	if (!m_pModel)
		return;

	m_pModel->SetSpecialWeaponEffect(dwWeaponEffect);
}
#endif

void CWikiRenderTarget::SetModelV3Eye(float x, float y, float z)
{
	m_v3Eye.x = x;
	m_v3Eye.y = y;
	m_v3Eye.z = z;
}

void CWikiRenderTarget::SetModelV3Target(float x, float y, float z)
{
	m_v3Target.x = x;
	m_v3Target.y = y;
	m_v3Target.z = z;
}
#endif
