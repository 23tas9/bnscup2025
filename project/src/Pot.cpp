#include "Pot.hpp"

Pot::Pot() : Object3D(ModelPath, ModelSize),
	m_filledModel(FilledModelPath) {

	Model::RegisterDiffuseTextures(m_filledModel, TextureDesc::MippedSRGB);
}

void Pot::draw(const Vec3& pos, const Optional<Food>& food) const {
	const Transformer3D t{ getMatrix(pos) };

	if (not food.has_value()) {
		m_model.draw();
	}
	else if (food->isBurned()) {
		m_filledModel.draw();
		m_filledModel.boundingBox().drawFrame(Palette::Red.removeSRGBCurve());
	}
	else {
		m_filledModel.draw();
	}
}
