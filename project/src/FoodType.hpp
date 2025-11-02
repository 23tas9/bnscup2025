#pragma once
#include <Siv3D.hpp>

enum class FoodType : uint8 {
	None = 0x00,

	Cabbage = 0x10,
	Carrot,
	Cheese,
	Onion,
	Mushroom,
	Meat,
	Tomato,
	Pepper,

	Stew = 0x40
};

enum class CookingState : uint8 {
	Raw,
	Chooped,
	Cooking,
	Done,
	Burned
};
