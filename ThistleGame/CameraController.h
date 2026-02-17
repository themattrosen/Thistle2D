#pragma once

#include "GameDefines.h"
#include "Thistle2D/Blackboard.h"
#include "Thistle2D/Camera.h"
#include "Thistle2D/GraphicsContext.h"
#include "Thistle2D/MoveableObject.h"

namespace tg
{
	class CameraController final : public th::MoveableObject
	{
	public:
		CameraController()
			: th::MoveableObject("CameraController")
		{}
		IMPLEMENT_CLONE(CameraController);

		void OnActivated() override
		{
			UpdatePosition();
		}
		void Update(float) override
		{
			UpdatePosition();
		}

	private:
		void UpdatePosition()
		{
			const auto playerPosition = th::GlobalBlackboard::Instance().TryGetValue<vec2>(PLAYER_POSITION);
			if (!playerPosition)
				return;

			auto* camera = th::GraphicsContext::Instance().GetCamera();
			const vec2 currentPosition = camera->GetPosition();

			const vec2 newPosition = LERP_VEC2(currentPosition, *playerPosition, s_LerpSpeed);
			camera->SetPosition(newPosition);
		}

		static constexpr float s_LerpSpeed = 0.3f;
	};
}