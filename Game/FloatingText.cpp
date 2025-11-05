#include "FloatingText.h"

FloatingText::FloatingText()
{
	setString("Default");
	setDuration(1000.0f);
	speed = 1.0f;
	setOrigin({text.getLocalBounds().width / 2.0f, text.getLocalBounds().height / 2.0f});
}

FloatingText::FloatingText(std::string s, float duration, float velocity)
{
	setString(s);
	setDuration(duration);
	speed = velocity;
	setOrigin({text.getLocalBounds().width / 2.0f, text.getLocalBounds().height / 2.0f});
}

void FloatingText::init(std::string s, float duration, float velocity)
{
	setString(s);
	setDuration(duration);
	speed = velocity;
	setOrigin({text.getLocalBounds().width / 2.0f, text.getLocalBounds().height / 2.0f});
}

void FloatingText::init(std::string s, sf::Vector2f position)
{
	setString(s);
	setOrigin({text.getLocalBounds().width / 2.0f, text.getLocalBounds().height / 2.0f});
	setPosition(position);
}

void FloatingText::update(sf::Time& elapsed)
{
	move(0.0f, -speed * elapsed.asMilliseconds());
	counter.add(elapsed.asMilliseconds());
	sf::Color currentColor = text.getFillColor();
	text.setFillColor({currentColor.r, currentColor.g, currentColor.b,
		static_cast<sf::Uint8>(255.0f * (100.0f - counter.getPerc()) / 100.0f)});
}

void FloatingText::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();

	target.draw(text, states);
	//target.draw(text, getTransform());
}