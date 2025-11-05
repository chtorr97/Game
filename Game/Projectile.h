#pragma once

#include "Displayable.h"
#include <SFML/Graphics.hpp>

class Projectile : public Displayable
{
public:
	Projectile();
	~Projectile();

	void init(sf::Vector2f _position, float _dir, float _velocity, int _life, sf::Texture* _tex);
	void init(sf::Vector2f _position, float _dir, float _velocity, int _life);

	void update(sf::Time& elapsed);
	void destroy();
	bool isDestroyed() const;

private:
	float dir;
	float velocity;
	Counter life;
};