#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include "utility.h"

class Animator
{
public:
	Animator();
	Animator(int _changeRate, sf::Vector2f _origin, sf::Vector2f _size, sf::Texture* _tex, sf::Vector2i _disposition);
	Animator(const Animator& other);
	~Animator();

	void next();
	const sf::IntRect get(sf::Time elapsed);
	const sf::IntRect get(int frame);

	void randomAnimation();
	void invert();

	sf::Texture* getTexture() const { return tex; }
	sf::Vector2f getSize() const { return size; }

	Animator& operator=(Animator arg);

private:
	sf::Vector2f origin; //starting point
	int counter; //current pic
	Counter changer;
	sf::Vector2i disposition; //frame disposition
	sf::Vector2f size;
	sf::Texture* tex;
	bool inversion; //make the animation run backward
};