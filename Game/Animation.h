#pragma once

#include "Displayable.h"
#include <SFML/Graphics.hpp>

class Animation : public Displayable
{
public:
	Animation();
	~Animation();

	void init(sf::Vector2f _position, Animator _animator);
	void update(sf::Time& elapsed);
	void update(int frame);

	void randomAnimation() { animator.randomAnimation(); }

private:
	Animator animator;
};