#include "Food.hpp"

Food::Food(FoodType type, const Array<FoodType>& materials) :
	m_type(type),
	m_name(GetNameFromType(type)),
	m_textureAssetName(U"Texture.UI.Food.{}"_fmt(m_name)),
	m_model(U"assets/model/foods/{}.obj"_fmt(m_name.lowercased())),
	m_timer(StartImmediately::No),
	m_materials(materials) {

	Model::RegisterDiffuseTextures(m_model, TextureDesc::MippedSRGB);
}

void Food::Draw2D(FoodType type, const Vec2& pos, const Size& size) {
	const auto& texture = TextureAsset(U"Texture.UI.Food.{}"_fmt(GetNameFromType(type)));

	if (texture.isEmpty()) return;

	texture.resized(size).drawAt(pos);
}

void Food::draw2D(const Vec2& pos, const Size& size) const {
	const auto& texture = TextureAsset(m_textureAssetName);
	if (texture.isEmpty()) return;

	texture.resized(size).drawAt(pos);
}
void Food::draw3D(const Vec3& pos) const {
	if (m_model.isEmpty()) return;
	if (m_type == FoodType::Stew) return;

	Box bb = m_model.boundingBox();

	const Vec3 scale{
		ModelSize / bb.w,
		1.0,
		ModelSize / bb.d
	};

	m_model.draw(Mat4x4::Scale(scale) * Mat4x4::Translate(pos));
}

void Food::update() {
	if (PerfectTime * m_materials.size() <= m_timer.sF()) {
		m_state = CookingState::Done;
	}
	if (BurnedTime * m_materials.size() <= m_timer.sF()) {
		m_state = CookingState::Burned;

		m_timer.pause();
	}
}

bool Food::startCook() {
	if (m_state == CookingState::Burned) return false;

	m_state = CookingState::Cooking;

	m_timer.start();

	return true;
}

bool Food::stopCook() {
	if (m_state != CookingState::Cooking && m_state != CookingState::Done) return false;

	m_timer.reset();

	return true;
}

bool Food::cookingStew() {
	m_materials = Array<FoodType>{ m_type }.append(getMaterials());

	m_type = FoodType::Stew;

	return true;
}

bool Food::addMaterial(FoodType type) {
	m_materials.push_back(type);

	startCook();

	return true;
}

bool Food::isCooked() const {
	return (m_state == CookingState::Done || m_state == CookingState::Burned);
}
bool Food::isBurned() const {
	return m_state == CookingState::Burned;
}

Optional<double> Food::getProgress() const {
	if (isCooked()) return none;

	return m_timer.sF() / (PerfectTime * m_materials.size());
}

FoodType Food::getType() const {
	return m_type;
}

CookingState Food::getState() const {
	return m_state;
}

String Food::getName() const {
	return m_name;
}

const Array<FoodType>& Food::getMaterials() const {
	return m_materials;
}

String Food::GetNameFromType(FoodType type) {
	switch (type) {
	case FoodType::None:
		return U"None";
	case FoodType::Cabbage:
		return U"Cabbage";
	case FoodType::Carrot:
		return U"Carrot";
	case FoodType::Cheese:
		return U"Cheese";
	case FoodType::Onion:
		return U"Onion";
	case FoodType::Mushroom:
		return U"Mushroom";
	case FoodType::Meat:
		return U"Meat";
	case FoodType::Tomato:
		return U"Tomato";
	case FoodType::Pepper:
		return U"Pepper";

	case FoodType::Stew:
		return U"Stew";

	default:
		return {};
	}
}
