#include <Siv3D.hpp>	// v0.6.16
#include "GameManager.hpp"

#include "Scene/Common.hpp"
#include "Scene/GameScene.hpp"

#include "CoTaskLib.hpp"

void Main() {
	Co::Init();
	Addon::Register<GameManager>(GameManager::AddonName());

	Window::Resize(GameManager::DefaultWindowSize());
	Scene::SetResizeMode(ResizeMode::Keep);
	Window::SetFullscreen(true);

	TextureAsset::Register(U"UVMap", U"example/texture/uv.png", TextureDesc::MippedSRGB);

	if (
		not TextureAsset::Register(U"Texture.UI.Bar.Shadow", U"assets/texture/bar_shadow_square_large.png", TextureDesc::MippedSRGB) ||
		not TextureAsset::Register(U"Texture.UI.Bar.Green", U"assets/texture/bar_square_gloss_large.png", TextureDesc::MippedSRGB)
	) throw Error{ U"Asset register error: Texture.Progress" };

	if (
		not TextureAsset::Register(U"Texture.UI.Food.Cabbage", U"assets/model/foods/Previews/cabbage.png", TextureDesc::Mipped) ||
		not TextureAsset::Register(U"Texture.UI.Food.Carrot", U"assets/model/foods/Previews/carrot.png", TextureDesc::Mipped) ||
		not TextureAsset::Register(U"Texture.UI.Food.Cheese", U"assets/model/foods/Previews/cheese.png", TextureDesc::Mipped) ||
		not TextureAsset::Register(U"Texture.UI.Food.Meat", U"assets/model/foods/Previews/meat.png", TextureDesc::Mipped) ||
		not TextureAsset::Register(U"Texture.UI.Food.Mushroom", U"assets/model/foods/Previews/mushroom.png", TextureDesc::Mipped) ||
		not TextureAsset::Register(U"Texture.UI.Food.Onion", U"assets/model/foods/Previews/onion.png", TextureDesc::Mipped) ||
		not TextureAsset::Register(U"Texture.UI.Food.Tomato", U"assets/model/foods/Previews/tomato.png", TextureDesc::Mipped) ||
		not TextureAsset::Register(U"Texture.UI.Food.Pepper", U"assets/model/foods/Previews/pepper.png", TextureDesc::Mipped) ||
		not TextureAsset::Register(U"Texture.UI.Food.Stew", U"assets/model/foods/Previews/stew.png", TextureDesc::Mipped)
	) throw Error{ U"Asset register error: Texture.Food.Preview" };

	if (
		not FontAsset::Register(U"Font.UI.Normal", 24, U"assets/font/Kenney Future Narrow.ttf") ||
		not FontAsset::Register(U"Font.UI.Score", 64, U"assets/font/Kenney Future Narrow.ttf", FontStyle::Bold)
	) throw Error{ U"Asset register error: Font" };

	App scene;
	scene.add<GameScene>(SceneState::Game);

	while (System::Update()) {
		if (not scene.update()) break;
	}
}
