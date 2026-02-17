#pragma once

#include "Context.h"
#include "Manifold.h"
#include "PhysicsCommon.h"
#include "RecyclingList.h"

#include <set>

namespace th
{
	struct Shape;

	class PhysicsWorld final : public ContextSingleton<PhysicsWorld>
	{
	public:
		void Init() override;
		void Exit() override;
		void Update(float dt) override;
		void LateUpdate() override;

		// neither allocates or frees a shape
		void AddShape(Shape* shape);
		void DestroyShape(Shape* shape);

	private:
		void UpdateCollisions(float dt);
		void ResolveCollision(Shape& A, Shape& B, const Manifold& manifold, float dt);

		th::RecyclingList<Shape*> m_Shapes;

		std::set<Manifold> m_Contacts;
	};
}