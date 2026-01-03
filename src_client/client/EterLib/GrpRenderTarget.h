#pragma once

//#include "../UserInterface/InstanceBase.h"
#ifdef ENABLE_RT_EXTENSION
class CInstanceBase;
class CGraphicRenderTarget
{
private:
	CInstanceBase* model_;
	bool rotation_;
	bool created_;
	float cam_distance_;

	D3DXVECTOR3 light_position_;

public:
	CGraphicRenderTarget();
	~CGraphicRenderTarget();

	void SetRenderTarget(uint32_t race);
	void SetRenderHair(uint32_t vnum);
	void SetRenderArmor(uint32_t vnum);
	void SetRenderWeapon(uint32_t vnum);
	void SetRenderAcce(uint32_t vnum);
	void SetRenderAura(uint32_t vnum);
	void SetRenderEffectBody(uint32_t vnum);
	void SetRenderEffectWeapon(uint32_t vnum);
	void SetRenderScale(float x, float y, float z);

	void SetLightPosition(D3DXVECTOR3 light_position);
	const D3DXVECTOR3& GetLightPosition() const;

	void SetRenderDistance(float distance);
	float GetRenderDistance();

	void SetRotation(float rotation);
	float GetRotation();

	void SetRotationMode(bool enable);

	void Update();
	void Render(float x, float y, float width, float height);

	void Destroy();
};
#endif
