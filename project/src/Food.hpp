#pragma once
#include "FoodType.hpp"

class Food {
	static constexpr double ModelSize = 0.25;

	static constexpr double PerfectTime = 3.0;
	static constexpr double BurnedTime = PerfectTime + 2.0;

	FoodType m_type;
	String m_name;

	FilePath m_textureAssetName;
	Model m_model;

	Array<FoodType> m_materials = {};

	CookingState m_state;

	Stopwatch m_timer;

public:
	Food(FoodType = FoodType::None, const Array<FoodType>& = {});

	static void Draw2D(FoodType, const Vec2&, const Size&);

	void draw2D(const Vec2&, const Size&) const;
	void draw3D(const Vec3&) const;

	void update();

	bool startCook();
	bool stopCook();

	bool cookingStew();

	bool addMaterial(FoodType);

	bool isCooked() const;
	bool isBurned() const;

	Optional<double> getProgress() const;

	FoodType getType() const;
	CookingState getState() const;
	String getName() const;
	const Array<FoodType>& getMaterials() const;

	static String GetNameFromType(FoodType);
};
