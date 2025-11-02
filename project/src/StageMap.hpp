#pragma once
#include "Tile.hpp"

class StageMap {
public:
	static constexpr double TileScale = 0.5;

private:
	Grid<std::unique_ptr<Tile>> m_map;
	Mesh m_billboard;
	
public:
	StageMap(FilePathView);

	void update();
	void draw(const Mat4x4&) const;

	Size size() const;

	Vec3 center() const;

	const Grid<std::unique_ptr<Tile>>& getMap() const;

	const std::unique_ptr<Tile>& getTile(const Vec3&) const;
};
