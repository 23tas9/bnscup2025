#include "OrderSystem.hpp"
#include "GameManager.hpp"

OrderSystem::OrderSystem() :
	m_timer(StartImmediately::Yes) {

}

void OrderSystem::update() {
	if (m_freq < m_timer.sF()) {
		m_timer.restart();

		m_freq = OrderFreq + Random(OrderFreqWidth);

		const auto& orders = GameManager::GetOrders();

		if (orders.size() < MaxOrderCount) {
			FoodType type = FoodType::Stew;

			int32 materialCount = Random(1, MaxMaterialCount);
			Array<FoodType> materials{ };

			for ([[maybe_unused]] int32 i : step(materialCount)) {
				uint8 material = static_cast<uint8>(FoodType::Cabbage) + Random<uint8>(static_cast<uint8>(FoodType::Pepper) - static_cast<uint8>(FoodType::Cabbage));

				materials << static_cast<FoodType>(material);
			}

			GameManager::AddOrder(Food{
				type,
				materials
			});
		}
	}
}

void OrderSystem::draw() const {
	const Array<Food>& orders = GameManager::GetOrders();

	for (auto&& [i, order]	: Indexed(orders)) {
		const Vec2 pos = WindowMargin.movedBy(
			WindowPadding.x + i * (WindowMargin.x + WindowSize.x),
			WindowPadding.y
		);

		RectF{ pos, WindowSize }.rounded(16).draw();

		order.draw2D(pos.movedBy(FoodIconSize / 2), FoodIconSize);

		for (auto&& [j, material] : Indexed(order.getMaterials())) {
			Food::Draw2D(material, pos.movedBy(
				(FoodIconMargin.x + FoodIconSize.x) * j,
				FoodIconMargin.y + FoodIconSize.y
			) + FoodIconSize / 2, FoodIconSize);
		}
	}
}
