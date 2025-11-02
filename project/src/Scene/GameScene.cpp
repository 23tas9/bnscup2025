#include "GameScene.hpp"
#include "../GameManager.hpp"

GameScene::GameScene(const InitData& init) : IScene(init),
	m_camera(Scene::Size(), 90_deg, Vec3{ 0, 3, -0.5 }, Vec3::Zero(), Vec3::Up(), 0.2),
	m_renderTexture(Scene::Size(), HasDepth::Yes, HasMipMap::No),
	m_floorModel(FloorModelPath),
	m_map(StageMapDataPath),
	m_player(m_map.center()) {

	Model::RegisterDiffuseTextures(m_floorModel, TextureDesc::MippedSRGB);

	const Vec3 center = m_player.getPos();
	m_camera.setView(center.movedBy(CameraOffset), center);
}

void GameScene::update() {
	const Vec3 center = m_player.getPos();
	m_camera.setView(center.movedBy(CameraOffset), center);

	m_map.update();

	m_player.update(m_map).runAddTo(m_runner);

	m_orderSystem.update();
}

void GameScene::draw() const {
	Graphics3D::SetCameraTransform(m_camera);

	{
		const ScopedRenderTarget3D target{ m_renderTexture };
		m_renderTexture.clear(Palette::Black.removeSRGBCurve());

		drawFloor();
		m_map.draw(m_camera.billboard(Vec3::Zero(), Vec2{ 0.5, 0.1 }));
		m_player.draw(m_map);
	}

	{
		Graphics3D::Flush();
		m_renderTexture.resolve();
		Shader::LinearToScreen(m_renderTexture);
	}

	m_orderSystem.draw();
	FontAsset(U"Font.UI.Score")(U"Score: {:7d}"_fmt(GameManager::GetScore())).draw(Arg::bottomRight = Scene::Size().movedBy(-16, -16));
}

void GameScene::drawFloor() const {
	for (auto p : step(m_map.size())) {
		Vec3 pos{ p.x, -0.05, p.y + 1.0 };

		Mat4x4 mat = Mat4x4::Translate(pos) * Mat4x4::Scale(Vec3{ 0.5, 1.0, 0.5 });

		m_floorModel.draw(mat);
	}
}
