#pragma once
#include <Siv3D.hpp>
#include "Food.hpp"

class GameManager : public IAddon {
public:
	static constexpr StringView AddonName() {
		return U"GameManager";
	}

	static constexpr StringView GameName() {
		return U"シン・ゲキのキッチン";
	}

	static constexpr Size DefaultWindowSize() {
		return Size{ 1920, 1080 };
	}

	static bool CompleteOrder(const Food& food) {
		int32 firstMatch = -1;

		for (auto&& [i, order] : Indexed(m_orders)) {
			if (order.getType() != food.getType()) continue;
			if (firstMatch < 0) firstMatch = static_cast<int32>(i);

			if (order.getMaterials().sorted() == food.getMaterials().sorted()) {
				m_orders.remove_at(i);

				//Print << U"Matched and complete";

				return not food.isBurned();
			}
		}

		if (0 <= firstMatch) {
			//Print << U"Matched but uncomplete";
			m_orders.remove_at(firstMatch);
		}
		else {
			//Print << U"Unmatched";
			m_orders.pop_front();
		}

		return false;
	}

	static Array<Food> GetOrders() {
		return m_orders;
	}

	static void AddOrder(const Food& food) {
		m_orders << food;
	}

	static constexpr int64 GetOrderCompleteScore() {
		return 100;
	}

	static int64 GetScore() {
		return m_score;
	}

	static int64 AddScore(int64 score) {
		m_score += score;

		return m_score;
	}

private:
	inline static Array<Food> m_orders{};
	inline static int64 m_score = 0;
};
