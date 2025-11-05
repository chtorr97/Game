#include "utility.h"

namespace ut
{
	float mag(const sf::Vector2f& v)
	{
		return std::sqrt(std::pow(v.x, 2.0f) + std::pow(v.y, 2.0f));
	}

	float magP2(const sf::Vector2f& v)
	{
		return std::pow(v.x, 2.0f) + std::pow(v.y, 2.0f);
	}

	float angle(sf::Vector2f& v)
	{
		float angle = std::atan2(v.y, v.x) * TO_DEGREE;
		return angle >= 0.0f ? angle : angle + 360.0f;
	}

	void limit(sf::Vector2f& v, float max)
	{
		if (mag(v) > max)
		{
			v /= mag(v);
			v *= max;
		}
	}

	float angleBetween(const sf::Vector2f& v1, const sf::Vector2f& v2)
	{
		return std::acos((v1.x * v2.x + v1.y * v2.y) / (mag(v1) * mag(v2))) * TO_DEGREE;
	}

	void normalize(sf::Vector2f& v)
	{
		v /= mag(v);
	}

	float dist(const sf::Vector2f& v1, const sf::Vector2f& v2)
	{
		return mag(v1 - v2);
	}

	float distP2(const sf::Vector2f& v1, const sf::Vector2f& v2)
	{
		return magP2(v1 - v2);
	}

	sf::Vector2f toVector(float mag, float angle)
	{
		return sf::Vector2f(mag * std::cos(angle * TO_RADIAN), mag * std::sin(angle * TO_RADIAN));
	}

	float map(float value, float startMin, float startMax, float endMin, float endMax)
	{
		startMax -= startMin;
		value -= startMin;
		endMax -= endMin;
		return endMax * value / startMax + endMin;
	}
}