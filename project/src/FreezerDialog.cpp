#include "FreezerDialog.hpp"

FreezerDialog::FreezerDialog() :
	UpdaterSequenceBase<Food>(Co::Layer::Modal, Co::DrawIndex::Default)
{
	m_foods
		<< Food{ FoodType::Cabbage }
		<< Food{ FoodType::Carrot }
		<< Food{ FoodType::Cheese }
		<< Food{ FoodType::Meat }
		<< Food{ FoodType::Mushroom }
		<< Food{ FoodType::Onion }
		<< Food{ FoodType::Tomato }
		<< Food{ FoodType::Pepper };
}

void FreezerDialog::update() {
	RectF windowRect{ Arg::center = Scene::Center(), DialogWindowSize };

	if (MouseL.down() && !windowRect.mouseOver()) {
		requestFinish(Food{ FoodType::None });
		return;
	}

	Vec2 pos = windowRect.tl().movedBy(WindowPadding);

	for (auto&& [index, food] : Indexed(m_foods)) {
		const Size TileSize = (DialogWindowSize - WindowPadding * 2) / TileSeparates;
		const Size TextureSize = Vec2{ TileSize / 1.5 }.asPoint();

		RectF tileRect{ pos.movedBy(
			TileSize.x * static_cast<double>(index % TileSeparates.x),
			TileSize.y * Math::Floor(static_cast<double>(index) / TileSeparates.x)
		), TileSize };

		if (tileRect.leftClicked()) {
			requestFinish(food);
			break;
		}
	}
}

void FreezerDialog::draw() const {
	const Transformer2D t{ Mat3x2::Identity(), Mat3x2::Identity(), Transformer2D::Target::SetLocal };

	// 背景を暗く
	Scene::Rect().draw(ColorF{ 0.0, m_tweener.alpha() * 0.5 });

	//
	const auto scopedTween = m_tweener.applyScoped();

	RectF windowRect{ Arg::center = Scene::Center(), DialogWindowSize };

	windowRect.rounded(16).draw().drawFrame(2.0, Palette::Gray);

	Vec2 pos = windowRect.tl().movedBy(WindowPadding);

	for (auto&& [index, food] : Indexed(m_foods)) {
		const Size TileSize = (DialogWindowSize - WindowPadding * 2) / TileSeparates;
		const Size TextureSize = Vec2{ TileSize / 1.5 }.asPoint();

		RectF tileRect{ pos.movedBy(
			TileSize.x * static_cast<double>(index % TileSeparates.x),
			TileSize.y * Math::Floor(static_cast<double>(index) / TileSeparates.x)
		), TileSize };

		tileRect.drawShadow(Vec2::Zero(), 16);

		food.draw2D(tileRect.center(), TextureSize);
		FontAsset(U"Font.UI.Normal")(food.getName()).draw(Arg::bottomCenter = tileRect.bottomCenter().movedBy(0, -8), Palette::Black);

		if (tileRect.mouseOver()) {
			tileRect.drawFrame(4.0, Palette::Lightgreen);
		}
	}
}

Co::Task<void> FreezerDialog::fadeIn() {
	co_await Co::All(
		m_tweener.fadeInAlpha(FadeDuration).play(),
		m_tweener.tweenScale(FadeDuration).fromTo(FadeInScaleFrom, FadeInScaleTo).play()
	);
}
Co::Task<void> FreezerDialog::fadeOut() {
	co_await Co::All(
		m_tweener.fadeOutAlpha(FadeDuration).play(),
		m_tweener.tweenScale(FadeDuration).fromTo(FadeInScaleTo, FadeInScaleFrom).play()
	);
}
