#pragma once

#include "Entity.h"
#include <SFML/Graphics.hpp>

class Displayable : public Entity
{
public:
	Displayable();
	~Displayable();

	void update();
	void draw(sf::RenderWindow& win);

protected:
	sf::RectangleShape rect;
	sf::Texture* tex;
	sf::Sprite sprite;

};