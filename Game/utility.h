#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>
#include "Counter.h"

namespace ut
{
	float mag(const sf::Vector2f& v);
	float magP2(const sf::Vector2f& v);
	//0 -> 360
	float angle(sf::Vector2f& v); // degree
	void limit(sf::Vector2f& v, float max);
	float angleBetween(const sf::Vector2f& v1, const sf::Vector2f& v2);
	void normalize(sf::Vector2f& v);
	float dist(const sf::Vector2f& v1, const sf::Vector2f& v2);
	float distP2(const sf::Vector2f& v1, const sf::Vector2f& v2);
	sf::Vector2f toVector(float mag, float angle);
	float map(float value, float startMin, float startMax, float endMin, float endMax);

	inline constexpr float PI = 3.14159265358979f;
	inline constexpr float TO_DEGREE = 180.0f / PI;
	inline constexpr float TO_RADIAN = PI / 180.0f;
	inline constexpr sf::Vector2f ZERO_VECTORf{0.0f, 0.0f};
	inline constexpr sf::Vector2i ZERO_VECTORi{0, 0};
	inline constexpr sf::Vector2f UNIT_VECTORf{1.0f, 1.0f};
	inline constexpr sf::Vector2i UNIT_VECTORi{1, 1};
}