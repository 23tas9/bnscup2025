#pragma once
#include "CoTaskLib.hpp"
#include "StageMap.hpp"
#include "Dish.hpp"
#include "Food.hpp"

class Player {
	static constexpr char32_t ModelPath[] = U"assets/model/figurine.obj";

	static constexpr double DishSize = 0.5;

	static constexpr double RotateSpeed = 0.1;

	static constexpr double MoveSpeed = 2.0;
	static constexpr double DashMult = 1.75;

	Model m_model;

	Vec3 m_pos;
	Quaternion m_rot;

	Optional<Dish> m_dish = none;
	Optional<Food> m_food = none;

	bool m_isDash = false;

public:
	Player(const Vec3&);

	Co::Task<> update(const StageMap&);
	Co::Task<> updatePickup(const std::unique_ptr<Tile>&);
	Co::Task<> updateAction(const std::unique_ptr<Tile>&);

	void updateMove(const StageMap&);

	void draw(const StageMap&) const;

	Vec3 getPos() const;
	Vec3 getPosInHand() const;
	Quaternion getRot() const;

	const std::unique_ptr<Tile>& getForwardTile(const StageMap&) const;

	bool checkMapCollision(const StageMap&, const Vec3&) const;
};
