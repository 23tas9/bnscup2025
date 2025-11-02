#pragma once
#include "Common.hpp"
#include "../StageMap.hpp"
#include "../Player.hpp"
#include "../OrderSystem.hpp"

class GameScene : public App::Scene {
	static constexpr char32_t FloorModelPath[] = U"E:/Media/kenny/furniture-kit/Models/OBJ Format/floorFull.obj";
	static constexpr char32_t StageMapDataPath[] = U"assets/data/endless.csv";
	static constexpr Vec3 CameraOffset{ 0.0, 3.0, -0.5 };

	DebugCamera3D m_camera;
	MSRenderTexture m_renderTexture;
	Model m_floorModel;

	StageMap m_map;
	Player m_player;

	Co::MultiRunner m_runner;

	OrderSystem m_orderSystem;

public:
	GameScene(const InitData&);

	void update() override;
	void draw() const override;
	void drawFloor() const;
};
