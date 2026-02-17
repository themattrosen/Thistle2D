#include "LevelGen.h"

#include "CameraController.h"
#include "CoinObject.h"
#include "PlayerController.h"
#include "PotionObject.h"
#include "ProjectileObject.h"
#include "SpawnerObject.h"
#include "WandController.h"
#include "Zombie.h"
#include "Thistle2D/AABB.h"
#include "Thistle2D/Blackboard.h"
#include "Thistle2D/Circle.h"
#include "Thistle2D/GameObjectFactory.h"
#include "Thistle2D/GameObjectManager.h"
#include "Thistle2D/MoveableObject.h"
#include "Thistle2D/PhysicalObject.h"
#include "Thistle2D/RenderableObject.h"

#include <fstream>
#include <unordered_map>

namespace
{
	void InitBlackboard()
	{
		auto& blackboard = th::GlobalBlackboard::Instance();
		blackboard.SetValue<int32>(COLLECTIBLE_COUNT, 0);
		blackboard.SetValue<int32>(POTION_COUNT, 0);
		blackboard.SetValue<vec2>(PLAYER_POSITION, vec2());
		blackboard.SetValue<float>(PLAYER_ROTATION, 0.f);
		blackboard.SetValue<vec2>(PLAYER_SCALE, vec2());
		blackboard.SetValue<int32>(ENEMY_COUNT, 0);
		blackboard.SetValue<tg::PlayerStats>(PLAYER_STATS, tg::PlayerStats{});
	}
}

void tg::level::GenerateArchetypes()
{
	auto& factory = th::GameObjectFactory::Instance();

	th::RenderableObject* floor = new th::RenderableObject("Floor", "FloorTile");
	floor->SetScale(s_TileSize);
	floor->SetZOrder(-1.f);
	factory.AddArchetype(s_TileArchetypes[ETile::Floor], floor);

	th::PhysicalObject* leftWall = new th::PhysicalObject("LeftWall", "WallLeft");
	{
		leftWall->SetScale(s_TileSize);
		leftWall->SetIsStatic(true);
		th::AABB* shape = new th::AABB(s_TileSize.x / 3.f, s_TileSize.y);
		shape->AddGroup(th::EPhysicsGroup::Terrain);
		shape->AddMask(th::EPhysicsGroup::Characters);
		shape->AddMask(th::EPhysicsGroup::Projectiles);
		leftWall->AddShape("Collider", shape);
		leftWall->AddTag(th::ETag::t_Wall);
		factory.AddArchetype(s_TileArchetypes[ETile::LeftWall], leftWall);
	}

	th::PhysicalObject* rightWall = new th::PhysicalObject("RightWall", "WallRight");
	{
		rightWall->SetScale(s_TileSize);
		rightWall->SetIsStatic(true);
		th::AABB* shape = new th::AABB(s_TileSize.x / 3.f, s_TileSize.y);
		shape->AddGroup(th::EPhysicsGroup::Terrain);
		shape->AddMask(th::EPhysicsGroup::Characters);
		shape->AddMask(th::EPhysicsGroup::Projectiles);
		rightWall->AddShape("Collider", shape);
		rightWall->AddTag(th::ETag::t_Wall);
		factory.AddArchetype(s_TileArchetypes[ETile::RightWall], rightWall);
	}

	th::PhysicalObject* wall = new th::PhysicalObject("Wall", "Wall");
	{
		wall->SetScale(s_TileSize);
		wall->SetIsStatic(true);
		th::AABB* shape = new th::AABB(s_TileSize.x, s_TileSize.y);
		shape->AddGroup(th::EPhysicsGroup::Terrain);
		shape->AddMask(th::EPhysicsGroup::Characters);
		shape->AddMask(th::EPhysicsGroup::Projectiles);
		wall->AddShape("Collider", shape);
		wall->AddTag(th::ETag::t_Wall);
		factory.AddArchetype(s_TileArchetypes[ETile::Wall], wall);
	}

	th::PhysicalObject* pillar = new th::PhysicalObject("Pillar", "Pillar");
	{
		pillar->SetScale(s_TileSize);
		pillar->SetIsStatic(true);
		th::AABB* shape = new th::AABB(s_TileSize.x / 3.f, s_TileSize.y);
		shape->AddGroup(th::EPhysicsGroup::Terrain);
		shape->AddMask(th::EPhysicsGroup::Characters);
		shape->AddMask(th::EPhysicsGroup::Projectiles);
		pillar->AddShape("Collider", shape);
		pillar->AddTag(th::ETag::t_Wall);
		pillar->SetDebugDraw(false);
		factory.AddArchetype(s_TileArchetypes[ETile::Pillar], pillar);
	}

	tg::PlayerController* character = new tg::PlayerController("WizardOld");
	{
		character->SetScale(s_TileSize);
		th::AABB* shape = new th::AABB(s_TileSize.x / 3.f, s_TileSize.y * 0.8f, vec2(0.f, -0.3f));
		shape->AddGroup(th::EPhysicsGroup::Characters);
		shape->AddGroup(th::EPhysicsGroup::Player);
		shape->AddMask(th::EPhysicsGroup::NPC);
		shape->AddMask(th::EPhysicsGroup::Terrain);
		shape->AddMask(th::EPhysicsGroup::Collectible);
		character->AddShape("Collider", shape);
		character->AddTag(th::ETag::t_Player);
		character->SetZOrder(3.f);
		character->SetDebugDraw(false);
		factory.AddArchetype(s_TileArchetypes[ETile::Character], character);
	}

	tg::WandController* wand = new tg::WandController("Weapon", "Projectile");
	{
		wand->AddTag(th::ETag::t_Player);
		wand->SetZOrder(3.5f);
		factory.AddArchetype("Wand", wand);
	}

	tg::ProjectileObject* projectile = new tg::ProjectileObject("Projectile", "Projectile");
	{
		projectile->AddTag(th::ETag::t_Projectile);
		projectile->SetZOrder(4.f);
		th::Circle* shape = new th::Circle(1.f);
		shape->AddGroup(th::EPhysicsGroup::Projectiles);
		shape->AddMask(th::EPhysicsGroup::Terrain);
		shape->AddMask(th::EPhysicsGroup::NPC);
		projectile->AddShape("Collider", shape);
		factory.AddArchetype("Projectile", projectile);
	}

	SpawnerObject* fastZombieSpawner = new SpawnerObject("ZombieSpawner", "Zombie", "", 3.f, 0.1f);
	factory.AddArchetype(s_TileArchetypes[ETile::ZombieSpawner], fastZombieSpawner);

	SpawnerObject* zombieSpawner = new SpawnerObject("FastZombieSpawner", "FastZombie", "", 3.f, 0.1f);
	factory.AddArchetype(s_TileArchetypes[ETile::FastZombieSpawner], zombieSpawner);

	SpawnerObject* bigZombieSpawner = new SpawnerObject("BigZombieSpawner", "BigZombie", "", 3.f, 0.1f);
	factory.AddArchetype(s_TileArchetypes[ETile::BigZombieSpawner], bigZombieSpawner);

	SpawnerObject* potionSpawner = new SpawnerObject("PotionSpawner", POTION_ARCHETYPE, "", 0.f, 0.f);
	factory.AddArchetype(s_TileArchetypes[ETile::PotionSpawner], potionSpawner);

	CameraController* cameraController = new CameraController();
	factory.AddArchetype("CameraController", cameraController);

	CoinObject* coinObject = new CoinObject("Coin");
	{
		coinObject->AddTag(th::ETag::t_Collectible);
		coinObject->SetScale(tg::s_TileSize * 0.5f);
		coinObject->SetZOrder(0.5f);
		th::Circle* shape = coinObject->ModifyShape()->GetAs<th::Circle>();
		shape->m_Radius = tg::s_TileSize.x * 0.5f;
		shape->AddGroup(th::EPhysicsGroup::Collectible);
		shape->AddMask(th::EPhysicsGroup::Player);
		factory.AddArchetype(COIN_ARCHETYPE, coinObject);
	}

	Zombie* zombie = new Zombie("Zombie", "Zombie", 1);
	{
		zombie->AddTag(th::ETag::t_Enemy);
		zombie->SetScale(s_TileSize);
		zombie->SetZOrder(1.f);
		zombie->SetDamage(1);

		const vec2 localPosition(0.2f, -0.1f);
		th::AABB* shape = new th::AABB(tg::s_TileSize.x * 0.6f, tg::s_TileSize.y * 0.8f, localPosition);
		shape->AddGroup(th::EPhysicsGroup::Characters);
		shape->AddGroup(th::EPhysicsGroup::NPC);
		shape->AddMask(th::EPhysicsGroup::Projectiles);
		shape->AddMask(th::EPhysicsGroup::Player);
		shape->AddMask(th::EPhysicsGroup::Terrain);
		zombie->AddShape("Collider", shape);
		factory.AddArchetype("Zombie", zombie);
	}

	Zombie* fastZombie = new Zombie("FastZombie", "Zombie", 2);
	{
		fastZombie->AddTag(th::ETag::t_Enemy);
		fastZombie->SetScale(s_TileSize);
		fastZombie->SetZOrder(1.f);
		fastZombie->SetMoveSpeed(3.f);
		fastZombie->SetDamage(1);

		const vec2 localPosition(0.2f, -0.1f);
		th::AABB* shape = new th::AABB(tg::s_TileSize.x * 0.6f, tg::s_TileSize.y * 0.8f, localPosition);
		shape->AddGroup(th::EPhysicsGroup::Characters);
		shape->AddGroup(th::EPhysicsGroup::NPC);
		shape->AddMask(th::EPhysicsGroup::Projectiles);
		shape->AddMask(th::EPhysicsGroup::Player);
		shape->AddMask(th::EPhysicsGroup::Terrain);
		fastZombie->AddShape("Collider", shape);
		factory.AddArchetype("FastZombie", fastZombie);
	}

	Zombie* bigZombie = new Zombie("BigZombie", "Zombie", 5);
	{
		bigZombie->AddTag(th::ETag::t_Enemy);
		bigZombie->SetScale(s_TileSize * 2);
		bigZombie->SetZOrder(1.f);
		bigZombie->SetMoveSpeed(0.6f);
		bigZombie->SetDamage(2);

		const vec2 localPosition(0.2f, -0.1f);
		th::AABB* shape = new th::AABB(tg::s_TileSize.x * 0.6f * 2.f, tg::s_TileSize.y * 0.8f * 2.f, localPosition);
		shape->AddGroup(th::EPhysicsGroup::Characters);
		shape->AddGroup(th::EPhysicsGroup::NPC);
		shape->AddMask(th::EPhysicsGroup::Projectiles);
		shape->AddMask(th::EPhysicsGroup::Player);
		shape->AddMask(th::EPhysicsGroup::Terrain);
		bigZombie->AddShape("Collider", shape);
		factory.AddArchetype("BigZombie", bigZombie);
	}

	PotionObject* potion = new PotionObject("Potion");
	{
		potion->AddTag(th::ETag::t_Potion);
		potion->SetScale(s_TileSize * 0.5f);
		potion->SetZOrder(0.5f);
		th::Circle* shape = potion->ModifyShape()->GetAs<th::Circle>();
		shape->m_Radius = tg::s_TileSize.x * 0.5f;
		shape->AddGroup(th::EPhysicsGroup::Collectible);
		shape->AddMask(th::EPhysicsGroup::Player);
		factory.AddArchetype(POTION_ARCHETYPE, potion);
	}
}

th::GameObject* tg::level::Generate(tg::ETile tileKey, const vec2& pos)
{
	th::GameObject* newObject = th::GameObjectFactory::Instance().Create(s_TileArchetypes[tileKey], s_TileArchetypes[tileKey]);
	auto* moveable = dynamic_cast<th::MoveableObject*>(newObject);
	ASSERT(moveable);
	moveable->SetPosition(pos);

	return newObject;
}

bool tg::level::ReadLevelMap(const std::string& levelMapPath, std::vector<TilePosition>& out_TilePositions)
{
	std::ifstream levelFile(levelMapPath.c_str());
	if (!levelFile.is_open())
		return false;

	// setup tile map
	std::unordered_map<char, ETile> tileMap;
	for (int32 i = 0; i < ETile::MAX; ++i)
	{
		tileMap[s_TileKeys[i]] = static_cast<ETile>(i);
	}

	// read each line of text
	std::vector<std::string> fileLines;
	std::string nextLine;
	while (std::getline(levelFile, nextLine))
	{
		fileLines.push_back(nextLine);
	}

	vec2 nextPos;
	for (const std::string& line : fileLines)
	{
		for (const char& key : line)
		{
			// early skip for unsupported keys
			if (!tileMap.contains(key))
			{
				nextPos.x += s_TileSize.x;
				continue;
			}

			const ETile tile = tileMap[key];
			out_TilePositions.push_back(TilePosition{ .m_Tile = tile, .m_Position = nextPos });

			if (s_NeedsFloorTile[tile])
			{
				out_TilePositions.push_back(TilePosition{ .m_Tile = ETile::Floor, .m_Position = nextPos });
			}

			nextPos.x += s_TileSize.x;
		}

		nextPos.y += s_TileSize.y;
		nextPos.x = 0.f;
	}

	return true;
}

bool tg::level::CreateLevel(const std::string& levelMapPath)
{
	InitBlackboard();

	std::vector<TilePosition> positions;
	const bool result = ReadLevelMap(levelMapPath, positions);
	if (!result)
		return false;

	for (const TilePosition& tilePosition : positions)
	{
		auto* gameObject = Generate(tilePosition.m_Tile, tilePosition.m_Position);
		ASSERT(gameObject);
		if (!gameObject)
			return false;

		th::GameObjectManager::Instance().AddObject(gameObject);
	}

	th::GameObjectManager::Instance().AddObject(th::GameObjectFactory::Instance().Create("CameraController", "CameraController"));
	th::GameObjectManager::Instance().AddObject(th::GameObjectFactory::Instance().Create("Wand", "Wand"));

	return true;
}
