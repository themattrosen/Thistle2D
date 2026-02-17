#pragma once

#include "UpgradeTypes.h"
#include "Thistle2D/RenderableObject.h"

namespace tg
{
	class UpgradeCardObject final : public th::RenderableObject
	{
		using base = th::RenderableObject;
	public:
		UpgradeCardObject(const std::string& name, const th::TTextureID& texture, tg::EUpgradeType upgradeType);
		IMPLEMENT_CLONE(UpgradeCardObject);

		void Init() override;
		void Exit() override;
		void OnActivated() override;
		void OnDeactivated() override;
		void Update(float dt) override;

		void Select();
		void WasNotSelected();
		void Hover();
		void UnHover();
		void SetSelectPosition(EUpgradeSelectPosition selectPosition) { m_SelectPosition = selectPosition; }

		EUpgradeType GetUpgradeType() const { return m_UpgradeType; }
		bool IsHovered() const { return m_IsHovered; }

	private:
		vec2 GetTargetPosition();

		tg::EUpgradeType m_UpgradeType = tg::EUpgradeType::_MAX;
		bool m_IsHovered = false;
		bool m_IsSelected = false;
		bool m_WasNotSelected = false;
		float m_ExpandAmount = 0.f;
		float m_IsSelectedTimer = 0.f;
		EUpgradeSelectPosition m_SelectPosition = EUpgradeSelectPosition::Center;
	};
}