#pragma once
#include "Object3D.hpp"
#include "Food.hpp"

class Pot : public Object3D {
	static constexpr char32_t ModelPath[] = U"assets/model/pot.obj";
	static constexpr char32_t FilledModelPath[] = U"assets/model/pot-stew.obj";
	static constexpr Vec3 ModelSize{ 0.6, 0.6, 0.6 };

	Model m_filledModel;
public:
	Pot();

	void draw(const Vec3&, const Optional<Food>&) const;
};
