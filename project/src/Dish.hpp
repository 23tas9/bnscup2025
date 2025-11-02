#pragma once
#include "Object3D.hpp"
#include "Food.hpp"

class Dish : public Object3D{
	static constexpr char32_t ModelPath[] = U"assets/model/plate.obj";
	static constexpr char32_t FilledModelPath[] = U"assets/model/plate-dinner.obj";
	static constexpr Vec3 ModelSize{ 0.4, 0.4, 0.4 };

	Model m_filledModel;

	Optional<Food> m_food;
public:
	Dish();

	void draw(const Vec3&) const override;

	bool putOnFood(const Food&);

	bool hasFood() const;

	Food getFood() const;
};
