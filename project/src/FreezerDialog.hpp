#pragma once

#include "CoTaskLib.hpp"
#include "Food.hpp"

class FreezerDialog : public Co::UpdaterSequenceBase<Food> {
	static constexpr Size DialogWindowSize{ 1280, 720 };

	static constexpr Duration FadeDuration = 0.1s;
	static constexpr Vec2 FadeInScaleFrom{ 0.8, 0.8 };
	static constexpr Vec2 FadeInScaleTo{ 1.0, 1.0 };

	static constexpr Size WindowPadding{ 16, 16 };
	static constexpr Size TileSeparates{ 4, 3 };

	Co::Tweener m_tweener;

	Array<Food> m_foods;

public:
	FreezerDialog();

	void update() override;
	void draw() const override;

	Co::Task<void> fadeIn() override;
	Co::Task<void> fadeOut() override;
};
