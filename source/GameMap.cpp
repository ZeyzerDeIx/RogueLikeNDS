#include "GameMap.h"
#include "Camera.h"
#include "GameContext.h"
#include <limits>

using namespace std;


void GameMap::Update(FixedPoint dt)
{
	if(Vector2i const& offset = GameContext::Get().m_Camera->GetMetaTileOffset();  offset != m_LastOffset)
	{
		Vector2i delta = offset - m_LastOffset;

		if (std::abs(delta.x) > 1 || std::abs(delta.y) > 1)
		{
			m_TileMap.UpdateAllMetaTiles(offset);
		}
		else
		{
			if (delta.x > 0)
				m_TileMap.UpdateMetaTileLine(DIRECTION::RIGHT, offset);
			else if (delta.x < 0)
				m_TileMap.UpdateMetaTileLine(DIRECTION::LEFT, offset);

			if (delta.y > 0)
				m_TileMap.UpdateMetaTileLine(DIRECTION::BOT, offset);
			else if (delta.y < 0)
				m_TileMap.UpdateMetaTileLine(DIRECTION::TOP, offset);
		}

		m_LastOffset = offset;
	}

	m_TileMap.Flush();
}

META_TILE::Type GameMap::GetTile(const Vector2i& tileCoordinate) const
{
	Vector2i realCoordinate = tileCoordinate + Vector2i{GAME_MAP::SIZE_W/2,GAME_MAP::SIZE_H/2};
	if (realCoordinate.x < 0 || realCoordinate.x >= GAME_MAP::SIZE_W ||
		realCoordinate.y < 0 || realCoordinate.y >= GAME_MAP::SIZE_H)
	{
		return META_TILE::Type::Wall;
	}
	return m_Map[realCoordinate.x * GAME_MAP::SIZE_W + realCoordinate.y];
}

bool GameMap::IsCrossable(const Vector2i& tileCoordinate) const
{
	return GetTile(tileCoordinate) != META_TILE::Type::Wall;
}

void GameMap::SetTile(const Vector2i& tileCoordinate, META_TILE::Type tileType)
{
	Vector2i realCoordinate = tileCoordinate + Vector2i{GAME_MAP::SIZE_W/2,GAME_MAP::SIZE_H/2};
	if (realCoordinate.x < 0 || realCoordinate.x >= GAME_MAP::SIZE_W ||
		realCoordinate.y < 0 || realCoordinate.y >= GAME_MAP::SIZE_H)
	{
		return;
	}
	m_Map[realCoordinate.x * GAME_MAP::SIZE_W + realCoordinate.y] = tileType;
}

void GameMap::CollapseTile(const Vector2i& tileCoordinate)
{
	SetTile(tileCoordinate, META_TILE::Type::Path);
	m_TileMap.UpdateTileIfVisible(tileCoordinate);
}

void GameMap::CreateRoom(const Room& room)
{
	for (int dx = 0; dx < room.Size.x; ++dx)
		for (int dy = 0; dy < room.Size.y; ++dy)
			CollapseTile({room.Coordinate.x + dx, room.Coordinate.y + dy});
}



GameMap::GameMap(const string& name): GameObject(name), m_TileMap(this)
{
	m_Map.fill(META_TILE::Type::Wall);
	CreateRoom({{-2,-2},{5,5}});
}