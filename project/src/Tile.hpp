#pragma once
#include "TileType.hpp"
#include "Dish.hpp"
#include "Pot.hpp"
#include "Food.hpp"
#include "CoTaskLib.hpp"

class Tile {
public:
	static constexpr char32_t DishModelPath[] = U"assets/model/plate.obj";
	static constexpr double ModelSize = 0.5;
	static constexpr double ProgressSpeed = 3.0;

private:
	TileType m_type;
	Model m_dishModel;

protected:
	Model m_model;
	Vec3 m_pos;
	Quaternion m_rotate;
	Array<Dish> m_dishes;

	Optional<Pot> m_pot;
	Optional<double> m_progress;
	Optional<Food> m_food;

public:
	Tile(const TileType&, FilePathView, const Vec3&, const Quaternion& = Quaternion::Identity());

	void update();
	void draw() const;

	virtual Co::Task<Food> triggerAction();

	Vec3 getAttachmentPos(size_t = 0) const;
	TileType getType() const;
	Mat4x4 getMatrix() const;
	const Model& getModel() const;
	Box getBoundingBox() const;
	Optional<double> getProgress() const;

	bool hasDishes() const;

	Optional<Dish> pickUpDish();
	bool putOnDish(Dish&);

	Optional<Food> pickUpFood(bool);
	bool putOnFood(Food);

	static std::unique_ptr<Tile> Create(const TileType&, const Vec3&, uint8 = 0);
};

class CabinetTile : public Tile {
	static constexpr char32_t ModelPath[] = U"assets/model/kitchenCabinet.obj";
public:
	CabinetTile(const Vec3&, uint8);
};

class CabinetCornerTile : public Tile {
	static constexpr char32_t ModelPath[] = U"assets/model/kitchenCabinetCornerInner.obj";
public:
	CabinetCornerTile(const Vec3&, uint8);
};

class FreezerTile : public Tile {
	static constexpr char32_t ModelPath[] = U"assets/model/kitchenFridgeSmall.obj";

	bool m_isOpend = false;

public:
	FreezerTile(const Vec3&);

	Co::Task<Food> triggerAction() override;
};

class CookerTile : public Tile {
	static constexpr char32_t ModelPath[] = U"assets/model/kitchenStove.obj";
public:
	CookerTile(const Vec3&);

	Co::Task<Food> triggerAction() override;
};

class SinkTile : public Tile {
	static constexpr char32_t ModelPath[] = U"assets/model/kitchenSink.obj";
public:
	SinkTile(const Vec3&);
};

class CounterTile : public Tile {
	static constexpr char32_t ModelPath[] = U"assets/model/counter.obj";

public:
	CounterTile(const Vec3&, uint8);
};
