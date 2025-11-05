#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Counter.h"
#include "utility.h"

class FloatingText : public sf::Drawable, public sf::Transformable
{
public:
	FloatingText();
	FloatingText(std::string s, float duration, float velocity);

	void init(std::string s, float duration, float velocity);
	void init(std::string s, sf::Vector2f position);

	void update(sf::Time& elapsed);

	void setString(std::string s) { text.setString(s); }
	void setSize(unsigned int s) { text.setCharacterSize(s); }
	void setFont(const sf::Font& f) { text.setFont(f); }
	void setColor(sf::Color c) { text.setFillColor(c); }
	void setDuration(float millis) { counter.setTot(millis); }
	void setSpeed(float velocity) { speed = velocity; }
	bool isDestroyed() const { return counter.isFull(); }

private:
	sf::Text text;
	Counter counter;
	float speed;

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};