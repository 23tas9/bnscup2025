#include "Dish.hpp"

Dish::Dish() : Object3D(ModelPath, ModelSize),
	m_filledModel(FilledModelPath) {

	Model::RegisterDiffuseTextures(m_filledModel, TextureDesc::MippedSRGB);
}

void Dish::draw(const Vec3& pos) const {
	const Transformer3D t{ getMatrix(pos) };

	if (hasFood()) m_filledModel.draw();
	else m_model.draw();
}

bool Dish::putOnFood(const Food& food) {
	if (hasFood()) return false;

	m_food = food;

	return true;
}

bool Dish::hasFood() const {
	return m_food.has_value();
}

Food Dish::getFood() const {
	return m_food.value();
}
