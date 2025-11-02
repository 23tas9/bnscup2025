#include "Tile.hpp"
#include "FreezerDialog.hpp"
#include "GameManager.hpp"

/*
*	Tile
*/
Tile::Tile(const TileType& type, FilePathView path, const Vec3& pos, const Quaternion& quat) :
	m_type(type),
	m_pos(pos),
	m_rotate(quat),
	m_model(path),
	m_dishModel(DishModelPath),
	m_pot(none),
	m_progress(none),
	m_food(none) {

	Model::RegisterDiffuseTextures(m_model, TextureDesc::MippedSRGB);
	Model::RegisterDiffuseTextures(m_dishModel, TextureDesc::MippedSRGB);

	if (m_model.isEmpty()) throw Error{ U"Tile<{}> model is Empty"_fmt(static_cast<uint8>(m_type))};
	if (m_dishModel.isEmpty()) throw Error{ U"Dish model is Empty" };
}

void Tile::update() {
	if (m_food.has_value()) {
		m_food->update();
		m_progress = m_food->getProgress();

		if (m_food->isCooked()) {
		}
	}
}

void Tile::draw() const {
	m_model.draw(getMatrix());

	for (const auto& [i, dish] : Indexed(m_dishes)) {
		dish.draw(getAttachmentPos(i));
	}

	if (m_pot.has_value()) {
		m_pot->draw(getAttachmentPos(), m_food);
	}

	if (m_food.has_value()) {
		m_food->draw3D(getAttachmentPos());
	}
}

Co::Task<Food> Tile::triggerAction() {
	co_return {};
}

Vec3 Tile::getAttachmentPos(size_t i) const {
	Vec3 pos = m_pos.movedBy(
		-ModelSize / 2.0,
		m_model.boundingBox().h + i * m_dishModel.boundingBox().h / 2.0,
		-ModelSize / 2.0
	);

	if (m_type == TileType::Sink) {
		pos.moveBy(0.0, -m_model.boundingBox().h / 3.5, 0.0);
	}

	return pos;
}

TileType Tile::getType() const {
	return m_type;
}

Mat4x4 Tile::getMatrix() const {
	Box bb = m_model.boundingBox();

	const Vec3 scale{
		ModelSize / bb.w,
		1.0,
		ModelSize / bb.d
	};

	return
		Mat4x4::Scale(scale) *
		Mat4x4::Translate(m_pos) *
		Mat4x4::Rotate(Quaternion::RotateY(180_deg) * m_rotate, m_pos.movedBy(-0.25, 0.0, -0.25));
}

const Model& Tile::getModel() const {
	return m_model;
}

Box Tile::getBoundingBox() const {
	return m_model.boundingBox();
}

Optional<double> Tile::getProgress() const {
	return m_progress;
}

bool Tile::hasDishes() const {
	return 0 < m_dishes.size();
}

Optional<Dish> Tile::pickUpDish() {
	if (not hasDishes()) return none;

	Dish dish = m_dishes.back();

	m_dishes.pop_back();

	return dish;
}

bool Tile::putOnDish(Dish& dish) {
	if (m_type == TileType::Freezer) return false;

	// 食べ物が置いてあるならお皿は置けない
	if (m_food.has_value()) {
		if (dish.hasFood()) return false;
		if (m_food->getProgress().has_value()) return false;

		bool flag = dish.putOnFood(m_food.value());

		if (flag) m_food.reset();

		return false;
	}
	// 食べ物がないクッカーに対してはfalse
	if (m_type == TileType::Cooker) return false;

	// カウンターなら
	if (m_type == TileType::Counter) {
		bool result = GameManager::CompleteOrder(dish.getFood());
		int64 add = GameManager::GetOrderCompleteScore();

		Print << GameManager::AddScore(add * (result ? 1 : -1));

		return true;
	}

	m_dishes.push_back(dish);

	return true;
}

Optional<Food> Tile::pickUpFood(bool hasDish) {
	if (not m_food.has_value()) return none;
	if (m_type == TileType::Cooker && not hasDish) return none;

	// 調理中なら取れない
	if (m_progress.has_value()) return none;

	Food food = m_food.value();

	food.stopCook();

	m_food.reset();

	return food;
}

bool Tile::putOnFood(Food food) {
	if (m_type == TileType::Freezer) return false;

	// 皿が置いてあるなら食べ物は置けない
	if (hasDishes()) return false;

	if (m_food.has_value()) {
		if (m_food->getState() == CookingState::Burned) return false;
		if (m_food->getType() != FoodType::Stew) return false;

		return m_food->addMaterial(food.getType());
	}

	m_food = food;

	return true;
}

std::unique_ptr<Tile> Tile::Create(const TileType& type, const Vec3& pos, uint8 index) {
	switch (type) {
	case TileType::Cabinet:
		return std::make_unique<CabinetTile>(pos, index);

	case TileType::CabinetCorner:
		return std::make_unique<CabinetCornerTile>(pos, index);

	case TileType::Freezer:
		return std::make_unique<FreezerTile>(pos);

	case TileType::Cooker:
		return std::make_unique<CookerTile>(pos);

	case TileType::Sink:
		return std::make_unique<SinkTile>(pos);

	case TileType::Counter:
		return std::make_unique<CounterTile>(pos, index);

	default:
		return nullptr;
	}
}
/*
* 
*/
CabinetTile::CabinetTile(const Vec3& pos, uint8 index) :
	Tile(TileType::Cabinet, ModelPath, pos, Quaternion::RotateY(90_deg * index)){
	
}

/*
* 
*/
CabinetCornerTile::CabinetCornerTile(const Vec3& pos, uint8 index) :
	Tile(TileType::CabinetCorner, ModelPath, pos, Quaternion::RotateY(90_deg * index)) {

}

/*
* 
*/
FreezerTile::FreezerTile(const Vec3& pos) :
	Tile(TileType::Freezer, ModelPath, pos) {
	
}

Co::Task<Food> FreezerTile::triggerAction() {
	if (m_isOpend) co_return Food{ };

	if (not m_isOpend) m_isOpend = true;
	const Food food = co_await Co::Play<FreezerDialog>();

	m_isOpend = false;

	co_return food;
}

/*
* 
*/
CookerTile::CookerTile(const Vec3& pos) :
	Tile(TileType::Cooker, ModelPath, pos) {

	m_pot = Pot{ };
}

Co::Task<Food> CookerTile::triggerAction() {
	if (m_progress.has_value() || not m_food.has_value()) co_return {};

	m_progress = 0.0;

	m_food->cookingStew();
	m_food->startCook();

	co_return{};
}

/*
* 
*/
SinkTile::SinkTile(const Vec3& pos) :
	Tile(TileType::Sink, ModelPath, pos){

	for ([[maybe_unused]] int32 i : step(3)) {
		m_dishes.push_back(Dish{ });
	}
}

/*
* 
*/
CounterTile::CounterTile(const Vec3& pos, uint8 index) :
	Tile(TileType::Counter, ModelPath, pos, Quaternion::RotateY(90_deg * index)) {

}
