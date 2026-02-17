#include "LevelUpManager.h"

#include "LevelCommon.h"
#include "UpgradeCardObject.h"
#include "Stats.h"

#include "Thistle2D/Blackboard.h"
#include "Thistle2D/GameObjectFactory.h"
#include "Thistle2D/GameObjectManager.h"
#include "Thistle2D/InputManager.h"


void tg::LevelUpManager::InitArchetypes()
{
	auto& factory = th::GameObjectFactory::Instance();
	constexpr float s_ZOrder = 100.f;
	auto* healthUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::HealthUpgrade], s_UpgradeTextures[tg::EUpgradeType::HealthUpgrade], tg::EUpgradeType::HealthUpgrade);
	healthUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::HealthUpgrade], healthUpgrade);

	auto* dashUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::DashUpgrade], s_UpgradeTextures[tg::EUpgradeType::DashUpgrade], tg::EUpgradeType::DashUpgrade);
	dashUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::DashUpgrade], dashUpgrade);

	auto* countUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileCount], s_UpgradeTextures[tg::EUpgradeType::ProjectileCount], tg::EUpgradeType::ProjectileCount);
	countUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileCount], countUpgrade);

	auto* sizeUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileSize], s_UpgradeTextures[tg::EUpgradeType::ProjectileSize], tg::EUpgradeType::ProjectileSize);
	sizeUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileSize], sizeUpgrade);

	auto* rateUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileRate], s_UpgradeTextures[tg::EUpgradeType::ProjectileRate], tg::EUpgradeType::ProjectileRate);
	rateUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileRate], rateUpgrade);

	auto* speedUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileSpeed], s_UpgradeTextures[tg::EUpgradeType::ProjectileSpeed], tg::EUpgradeType::ProjectileSpeed);
	speedUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileSpeed], speedUpgrade);

	auto* damageUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileDamage], s_UpgradeTextures[tg::EUpgradeType::ProjectileDamage], tg::EUpgradeType::ProjectileDamage);
	damageUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileDamage], damageUpgrade);

	auto* bouncesUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileBounces], s_UpgradeTextures[tg::EUpgradeType::ProjectileBounces], tg::EUpgradeType::ProjectileBounces);
	bouncesUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileBounces], bouncesUpgrade);

	auto* forkingUpgrade = new UpgradeCardObject(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileForking], s_UpgradeTextures[tg::EUpgradeType::ProjectileForking], tg::EUpgradeType::ProjectileForking);
	forkingUpgrade->SetZOrder(s_ZOrder);
	factory.AddArchetype(s_UpgradeArchetypes[tg::EUpgradeType::ProjectileForking], forkingUpgrade);

	th::GlobalBlackboard::Instance().SetValue<int32>(UPGRADE_CARDS_ACTIVE, 0);
}

void tg::LevelUpManager::Update(float dt)
{
	if (m_JustStarted)
	{
		// choose which 3 upgrades to display
		tg::EUpgradeType first, second, third;

		first = static_cast<EUpgradeType>(RAND_BETWEEN(0, EUpgradeType::_MAX - 1));
		second = static_cast<EUpgradeType>(RAND_BETWEEN(0, EUpgradeType::_MAX - 1));
		third = static_cast<EUpgradeType>(RAND_BETWEEN(0, EUpgradeType::_MAX - 1));

		while (second == first)
		{
			second = static_cast<EUpgradeType>(RAND_BETWEEN(0, EUpgradeType::_MAX - 1));
		}

		while (third == first || third == second)
		{
			third = static_cast<EUpgradeType>(RAND_BETWEEN(0, EUpgradeType::_MAX - 1));
		}

		// create instances, set their select-position
		auto& factory = th::GameObjectFactory::Instance();
		auto* firstInstance = factory.CreateAs<UpgradeCardObject>(s_UpgradeArchetypes[first], s_UpgradeSelectPositionName[static_cast<int32>(EUpgradeSelectPosition::Left)]);
		firstInstance->SetSelectPosition(EUpgradeSelectPosition::Left);

		auto* secondInstance = factory.CreateAs<UpgradeCardObject>(s_UpgradeArchetypes[second], s_UpgradeSelectPositionName[static_cast<int32>(EUpgradeSelectPosition::Center)]);
		secondInstance->SetSelectPosition(EUpgradeSelectPosition::Center);

		auto* thirdInstance = factory.CreateAs<UpgradeCardObject>(s_UpgradeArchetypes[third], s_UpgradeSelectPositionName[static_cast<int32>(EUpgradeSelectPosition::Right)]);
		thirdInstance->SetSelectPosition(EUpgradeSelectPosition::Right);

		// add instances to game object manager
		auto& manager = th::GameObjectManager::Instance();
		m_ObjectIds[static_cast<int32>(EUpgradeSelectPosition::Left)] = manager.AddObject(firstInstance);
		m_ObjectIds[static_cast<int32>(EUpgradeSelectPosition::Center)] = manager.AddObject(secondInstance);
		m_ObjectIds[static_cast<int32>(EUpgradeSelectPosition::Right)] = manager.AddObject(thirdInstance);

		m_JustStarted = false;
		m_SelectingLevelUp = true;
	}

	if (!m_SelectingLevelUp)
		return;

	auto& inputManager = th::InputManager::Instance();
	EUpgradeSelectPosition oldHovered = EUpgradeSelectPosition::None;
	bool currentHoveredChanged = false;
	if (!m_FinishedSelecting)
	{
		if (inputManager.IsKeyTriggered(th::EKey::KeyA))
		{
			int32 currentInt = static_cast<int32>(m_CurrentHovered);
			currentInt = CLAMP(static_cast<int32>(EUpgradeSelectPosition::Left), static_cast<int32>(EUpgradeSelectPosition::Right), currentInt - 1);
			oldHovered = m_CurrentHovered;
			m_CurrentHovered = static_cast<EUpgradeSelectPosition>(currentInt);
			currentHoveredChanged = true;
		}
		else if (inputManager.IsKeyTriggered(th::EKey::KeyD))
		{
			int32 currentInt = static_cast<int32>(m_CurrentHovered);
			currentInt = CLAMP(static_cast<int32>(EUpgradeSelectPosition::Left), static_cast<int32>(EUpgradeSelectPosition::Right), currentInt + 1);
			oldHovered = m_CurrentHovered;
			m_CurrentHovered = static_cast<EUpgradeSelectPosition>(currentInt);
			currentHoveredChanged = true;
		}
		else if (inputManager.IsKeyTriggered(th::EKey::KeyS))
		{
			oldHovered = m_CurrentHovered;
			m_CurrentHovered = EUpgradeSelectPosition::None;
			currentHoveredChanged = true;
		}
		else if (m_CurrentHovered != EUpgradeSelectPosition::None &&
			(inputManager.IsKeyTriggered(th::EKey::KeyW) ||
				inputManager.IsKeyTriggered(th::EKey::KeySpace)))
		{
			auto& manager = th::GameObjectManager::Instance();
			auto* currentObject = manager.ModifyObjectAs<UpgradeCardObject>(m_ObjectIds[static_cast<int32>(m_CurrentHovered)]);
			currentObject->Select();

			for (int32 i = 0; i <= static_cast<int32>(EUpgradeSelectPosition::Right); ++i)
			{
				auto* oldObject = manager.ModifyObjectAs<UpgradeCardObject>(m_ObjectIds[i]);
				if (i == static_cast<int32>(m_CurrentHovered))
					continue;

				oldObject->WasNotSelected();
			}

			auto& blackboard = th::GlobalBlackboard::Instance();
			PlayerStats stats = blackboard.GetValue<PlayerStats>(PLAYER_STATS);
			stats.m_Upgrades[currentObject->GetUpgradeType()]++;
			blackboard.SetValue(PLAYER_STATS, stats);

			m_FinishedSelecting = true;
		}

		if (currentHoveredChanged)
		{
			auto& manager = th::GameObjectManager::Instance();
			if (oldHovered != EUpgradeSelectPosition::None)
			{
				auto* oldObject = manager.ModifyObjectAs<UpgradeCardObject>(m_ObjectIds[static_cast<int32>(oldHovered)]);
				oldObject->UnHover();
			}

			if (m_CurrentHovered != EUpgradeSelectPosition::None)
			{
				auto* newObject = manager.ModifyObjectAs<UpgradeCardObject>(m_ObjectIds[static_cast<int32>(m_CurrentHovered)]);
				newObject->Hover();
			}
		}
	}

	if (m_FinishedSelecting && th::GlobalBlackboard::Instance().GetValue<int32>(UPGRADE_CARDS_ACTIVE) == 0)
	{
		m_SelectingLevelUp = false;
		m_FinishedSelecting = false;
	}
}
