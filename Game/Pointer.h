#pragma once

#include <SFML/Graphics.hpp>
#include "Entity.h"

class Pointer
{
public:
	Pointer();
	Pointer(sf::RenderWindow* _window, sf::View* _view, Entity* _focus);

	void init(sf::RenderWindow* _window, sf::View* _view, Entity* _focus);

	void update();

	sf::RectangleShape getCursor() const { return cursor; }
	void setLimit(sf::Vector2f limit) { lvlSize = limit; }
	void setColor(sf::Color c) { color = c; }

private:
	sf::RectangleShape cursor;
	sf::View* view;
	sf::RenderWindow* window;
	Entity* focus;

	sf::Vector2f pos;
	sf::Vector2f ppos;
	sf::Vector2f pview; //previous view position
	sf::Vector2f lvlSize;

	static constexpr sf::Vector2f SIZE{10.0f, 10.0f};
	sf::Color color = sf::Color::Red;

	void checkEdges();
};