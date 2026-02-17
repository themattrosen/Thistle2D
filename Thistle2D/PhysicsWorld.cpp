#include "PhysicsWorld.h"

#include "EventManager.h"
#include "PhysicsEvents.h"
#include "Shape.h"

void th::PhysicsWorld::Init()
{
	m_Shapes.Reserve(s_ExpectedMaxObjects);
}

void th::PhysicsWorld::Exit()
{
	m_Contacts.clear();
	m_Shapes.Clear();
}

void th::PhysicsWorld::Update(float dt)
{
	UpdateCollisions(dt);
}

void th::PhysicsWorld::LateUpdate()
{
}

void th::PhysicsWorld::AddShape(Shape* shape)
{
	m_Shapes.Create(std::move(shape), shape->m_ID);
}

void th::PhysicsWorld::DestroyShape(Shape* shape)
{
	m_Shapes.Recycle(shape->m_ID);
}

void th::PhysicsWorld::UpdateCollisions(float dt)
{
	EventManager& eventManager(EventManager::Instance());

	for (auto iter1 = m_Shapes.begin(); iter1 != m_Shapes.end(); ++iter1)
	{
		auto iter2 = iter1;
		++iter2;

		Shape* A(*iter1);

		for (; iter2 != m_Shapes.end(); ++iter2)
		{
			Shape* B(*iter2);

			// skip case part of the same valid body
			if (A->m_Body == B->m_Body && A->m_Body != nullptr)
				continue;

			if (!A->CanCollideWith(B->m_Group) || !B->CanCollideWith(A->m_Group))
				continue;

			Manifold next;
			next.m_A = A->m_ID;
			next.m_B = B->m_ID;

			const bool wereColliding = A->m_JustCollided || B->m_JustCollided;

			if (A->CollidesWith(B, next))
			{
				if (!A->m_IsTrigger && !B->m_IsTrigger && A->m_Body && B->m_Body)
				{
					ResolveCollision(*A, *B, next, dt);
				}

				A->m_JustCollided = true;
				B->m_JustCollided = true;

				if (!wereColliding)
				{
					th::CollisionStartedEvent startedEvent;
					startedEvent.m_ObjA = A->m_GameObject;
					startedEvent.m_ObjB = B->m_GameObject;
					startedEvent.m_A = A;
					startedEvent.m_B = B;

					eventManager.SendEvent(&startedEvent);
				}
			}
			else
			{
				A->m_JustCollided = false;
				B->m_JustCollided = false;

				if (wereColliding)
				{
					th::CollisionEndedEvent endedEvent;
					endedEvent.m_ObjA = A->m_GameObject;
					endedEvent.m_ObjB = B->m_GameObject;
					endedEvent.m_A = A;
					endedEvent.m_B = B;

					eventManager.SendEvent(&endedEvent);
				}
			}
		}
	}
}

void th::PhysicsWorld::ResolveCollision(Shape& A, Shape& B, const Manifold& manifold, float dt)
{
	// simple resolution without rotation or restitution
	const vec2 positionA = A.GetPosition();
	const vec2 positionB = B.GetPosition();
	Body* bodyA = A.m_Body;
	Body* bodyB = B.m_Body;
	const vec2 velocityA = bodyA->m_Velocity;
	const vec2 velocityB = bodyB->m_Velocity;
	vec2 relativeVelocity = velocityB - velocityA;
	const float velocityAlongNormal = vec2::Dot(relativeVelocity, manifold.m_Normal);

	if (velocityAlongNormal < 0.f) 
		return;

	const float inverseMassA = bodyA->m_InvMass;
	const float inverseMassB = bodyB->m_InvMass;
	const float inverseMassSum = inverseMassA + inverseMassB;
	float j = -(1.f + s_Restitution) * vec2::Dot(relativeVelocity, manifold.m_Normal);
	j /= inverseMassSum;
	const vec2 impulse = manifold.m_Normal * j;
	const float massSum = bodyA->m_Mass + bodyB->m_Mass;
	const float ratioA = bodyA->m_Mass / massSum;
	const float ratioB = bodyB->m_Mass / massSum;
	bodyA->ApplyImpulse(impulse * ratioA * -1.f);
	bodyB->ApplyImpulse(impulse * ratioB);

	const float penetration = manifold.m_Penetration;
	
	const float penetrationPerInversemass = penetration / inverseMassSum;
	A.SetPosition(positionA + (manifold.m_Normal * penetrationPerInversemass * inverseMassA));
	B.SetPosition(positionB - (manifold.m_Normal * penetrationPerInversemass * inverseMassB));
}
