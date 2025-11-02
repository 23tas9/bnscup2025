#include "Player.hpp"

Player::Player(const Vec3& pos) :
	m_model(ModelPath),
	m_pos(pos),
	m_rot(Quaternion::Identity()) {

	Model::RegisterDiffuseTextures(m_model, TextureDesc::MippedSRGB);
}

Co::Task<> Player::update(const StageMap& map) {
	const double dt = Scene::DeltaTime();

	updateMove(map);

	const std::unique_ptr<Tile>& tile = getForwardTile(map);

	co_await Co::All(
		updatePickup(tile),
		updateAction(tile)
	);

	if (KeyShift.down()) {
		m_isDash = true;
	}
	if (KeyShift.up()) {
		m_isDash = false;
	}

	co_return;
}

Co::Task<> Player::updatePickup(const std::unique_ptr<Tile>& tile) {
	if (not KeyF.down() || not tile) co_return;

	// お皿を持っているなら
	if (m_dish.has_value()) {
		bool result = tile->putOnDish(m_dish.value());

		if (result) m_dish.reset();
		co_return;
	}
	else {
		if (not m_food.has_value()) {
			Optional<Dish> dish = tile->pickUpDish();

			if (dish.has_value()) m_dish = dish;
		}
	}

	// 食べ物を持っているなら
	if (m_food.has_value()) {
		bool result = tile->putOnFood(m_food.value());

		if (result) m_food.reset();
		if (tile->getType() == TileType::Cooker) {
			co_await tile->triggerAction();
		}

		co_return;
	}
	else {
		Optional<Food> food = tile->pickUpFood(m_dish.has_value());

		if (food.has_value()) m_food = food;
	}

	// 冷蔵庫なら冷蔵庫を開く
	if (tile->getType() == TileType::Freezer) {
		Food food = co_await tile->triggerAction();

		if (food.getType() != FoodType::None)
			m_food = food;

		co_return;
	}

	co_return;
}

Co::Task<> Player::updateAction(const std::unique_ptr<Tile>& tile) {
	if (not KeySpace.down() || not tile) co_return;

	// 冷蔵庫は無視
	if (tile->getType() == TileType::Freezer) co_return;

	co_await tile->triggerAction();

	co_return;
}

void Player::updateMove(const StageMap& map) {
	// 入力
	Vec2 dir{
		(KeyD.pressed() - KeyA.pressed()),
		(KeyW.pressed() - KeyS.pressed())
	};
	dir.normalize();

	// 移動後の向きへ
	const Quaternion targetRot = Quaternion::RotateY(dir.withY(-dir.y).getAngle());
	if (!targetRot.hasNaN()) {
		m_rot = m_rot.slerp(targetRot, RotateSpeed);
	}

	// 移動
	const Vec3 mov = Vec3{ dir.x, 0.0, dir.y } * Scene::DeltaTime() * MoveSpeed * (m_isDash ? DashMult:1.0);

	if (!checkMapCollision(map, m_pos + Vec3{ mov.x, 0.0, 0.0 })) {
		m_pos.moveBy(Vec3{ mov.x, 0.0, 0.0 });
	}
	if (!checkMapCollision(map, m_pos + Vec3{ 0.0, 0.0, mov.z })) {
		m_pos.moveBy(Vec3{ 0.0, 0.0, mov.z });
	}
}

bool Player::checkMapCollision(const StageMap& map, const Vec3& nextPos) const {
	Box bb = m_model.boundingBox();
	double halfSize = ((bb.w < bb.d) ? bb.d : bb.w) / 2.0;

	const Size mapSize = map.getMap().size(); // マップの行数

	const Vec3 adjustedPos = nextPos.movedBy(map.TileScale, 0.0, 0.0);

	// 1. Playerのバウンディングボックスのワールド座標
	const Vec3 playerMin = adjustedPos - Vec3{halfSize, 0.0, halfSize};
	const Vec3 playerMax = adjustedPos + Vec3{ halfSize, 0.0, halfSize };

	// 2. Playerが占めるグリッドの範囲を計算
	// StageMap::getGridIndex(worldPos) のロジックを Player 側で実行
	// X軸の最小/最大点から列インデックス(Col)を計算
	const int32 minCol = static_cast<int32>(Math::Floor(playerMin.x / map.TileScale));
	const int32 maxCol = static_cast<int32>(Math::Floor(playerMax.x / map.TileScale));

	// Z軸の最小/最大点から行インデックス(Row)を計算
	// Z軸は反転しているので注意
	const int32 minRow = static_cast<int32>(Math::Floor(static_cast<double>(mapSize.y) - (playerMax.z / map.TileScale)));
	const int32 maxRow = static_cast<int32>(Math::Floor(static_cast<double>(mapSize.y) - (playerMin.z / map.TileScale)));

	// 3. 範囲内の全タイルをチェック (minRow/maxRowは必ずループの順序が正しいように処理)
	for (int32 row = minRow; row <= maxRow; ++row) {
		for (int32 col = minCol; col <= maxCol; ++col) {

			// 4. マップ範囲チェックとタイルの取得
			if (row < 0 || row >= mapSize.y || col < 0 || col >= mapSize.x) {
				continue; // マップの範囲外は無視（あるいは落下判定などを追加）
			}

			const std::unique_ptr<Tile>& tile = map.getMap()[row][col]; // StageMapにこのヘルパー関数が必要

			if (tile) { // タイルチェック

				// 5. タイルのワールド座標のバウンディングボックスを計算
				// タイルの原点 m_pos = {col * TS, 0, (MaxRow * TS) - (row * TS)}
				const Vec3 tilePos = Vec3{ col * map.TileScale, 0, (mapSize.y * map.TileScale) - (row * map.TileScale) };

				// タイルは (col*TS, Z_pos) から (col*TS + TS, Z_pos - TS) の範囲を占める
				const Vec3 tileMin = Vec3{ tilePos.x, 0.0, tilePos.z - map.TileScale }; // Z軸の最小値
				const Vec3 tileMax = Vec3{ tilePos.x + map.TileScale, 0.0, tilePos.z };   // Z軸の最大値

				// 6. PlayerのAABBとタイルのAABBの衝突判定
				if (playerMin.x < tileMax.x && playerMax.x > tileMin.x &&
					playerMin.z < tileMax.z && playerMax.z > tileMin.z) {

					// 衝突が発生: この移動は不可能
					return true;
				}
			}
		}
	}

	// 衝突なし
	return false;
}

void Player::draw(const StageMap& map) const {
	Mat4x4 modelMat = Mat4x4::RotateY(180_deg) * Mat4x4::Rotate(m_rot) * Mat4x4::Translate(m_pos);
	
	m_model.draw(modelMat);

	if(m_dish.has_value()){
		m_dish->draw(getPosInHand());
	}

	if (m_food.has_value()) {
		m_food->draw3D(getPosInHand());
	}

	const std::unique_ptr<Tile>& tile = getForwardTile(map);
	if (tile) {
		const Transformer3D transformer{ tile->getMatrix() };

		tile->getBoundingBox().drawFrame();
	}
}

Vec3 Player::getPos() const {
	return m_pos;
}

Vec3 Player::getPosInHand() const {
	return m_pos + m_rot * Vec3{ 0.0, 0.5, 0.25 };
}

Quaternion Player::getRot() const {
	return m_rot;
}

const std::unique_ptr<Tile>& Player::getForwardTile(const StageMap& map) const {
	return map.getTile(m_pos + m_rot * Vec3::UnitZ() * map.TileScale);
}
