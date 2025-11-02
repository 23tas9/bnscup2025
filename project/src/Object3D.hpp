#pragma once
#include <Siv3D.hpp>

class Object3D {
protected:
	Model m_model;
	Vec3 m_size;

public:
	Object3D(FilePathView, const Vec3&);

	virtual void draw(const Vec3&) const;

	Mat4x4 getMatrix(const Vec3&) const;
};
