#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Animator.h"

class Entity
{
public:
	Entity();
	~Entity();

	bool intersects(Entity* e); //as circles

	void setPos(sf::Vector2f newPos) { pos = newPos; }
	void move(sf::Vector2f movement) { pos += movement; }
	sf::Vector2f getPos() const { return pos; }

	void setAngle(float newAngle) { angle = std::fmod(newAngle, 360.0f); if (angle < 0) angle += 360.0f; }
	void rotate(float rotation) { angle = std::fmod(angle + rotation, 360.0f); if (angle < 0) angle += 360.0f; }
	float getAngle() const { return angle; }

	void setSize(sf::Vector2f newSize) { size = newSize; }
	void setSizeX(float x) { size.x = x; }
	void setSizeY(float y) { size.y = y; }
	void scale(float factor) { size *= factor; }
	sf::Vector2f getSize() const { return size; }

	//add flag for intersections -> square to circle, circle to circle, etc

private:
	sf::Vector2f pos;
	float angle;
	sf::Vector2f size;
};