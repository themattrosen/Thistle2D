#pragma once

namespace th
{
	class GameInterface
	{
	public:
		virtual ~GameInterface() = default;
		virtual void Init() = 0;
		virtual void Update(float dt) = 0;
		virtual void LateUpdate() {}
		virtual void Exit() = 0;
	};
}
