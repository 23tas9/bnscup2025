#pragma once
#include <Siv3D/SceneManager.hpp>

enum class SceneState {
	Title,
	Menu,
	Game
};

struct GameData {

};

using App = s3d::SceneManager<SceneState, GameData>;
