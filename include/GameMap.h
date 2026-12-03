#pragma once

#include <bitset>

#include "pch.h"
#include "TileMap.h"
#include "Room.h"
#include "GameObject.h"


class GameMap: public GameObject
{
public:
	void Update(FixedPoint dt) override;

	[[nodiscard]] META_TILE::Type GetTile(const Vector2i& tileCoordinate) const;

	[[nodiscard]] bool IsCrossable(const Vector2i& tileCoordinate) const;
	[[nodiscard]] Vector2i GetLastOffset() const { return m_LastOffset; }

private:
	std::array<META_TILE::Type, GAME_MAP::SIZE_W * GAME_MAP::SIZE_H> m_Map{};
	TileMap m_TileMap;

	Vector2i m_LastOffset = {0,0};

	void SetTile(const Vector2i& tileCoordinate, META_TILE::Type tileType);

	void CollapseTile(const Vector2i& tileCoordinate);
	void CreateRoom(const Room& room);

	GameMap(const std::string& name);

	friend class GameObject;
};