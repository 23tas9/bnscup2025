#include "Object3D.hpp"

Object3D::Object3D(FilePathView path, const Vec3& size) :
	m_model(path),
	m_size(size) {

	Model::RegisterDiffuseTextures(m_model, TextureDesc::MippedSRGB);
}

void Object3D::draw(const Vec3& pos) const {
	m_model.draw(getMatrix(pos));
}

Mat4x4 Object3D::getMatrix(const Vec3& pos) const {
	return Mat4x4::Scale(m_size) * Mat4x4::Translate(pos);
}
