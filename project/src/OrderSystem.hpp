#pragma once
#include "Food.hpp"

class OrderSystem {
	static constexpr size_t MaxOrderCount = 4;

	static constexpr int32 MaxMaterialCount = 4;

	static constexpr double OrderFreq = 5.0;
	static constexpr double OrderFreqWidth = 10.0;

	static constexpr Size WindowSize{ 300, 160 };
	static constexpr Vec2 WindowMargin{ 16, 16 };
	static constexpr Vec2 WindowPadding{ 8, 8 };

	static constexpr Size FoodIconSize{ 64, 64 };
	static constexpr Vec2 FoodIconMargin{ 16, 16 };

	Stopwatch m_timer;

	double m_freq = OrderFreq;

public:
	OrderSystem();

	void update();
	void draw() const;
};
