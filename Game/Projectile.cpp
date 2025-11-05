#include "Projectile.h"

Projectile::Projectile()
{
	Displayable();
	velocity = 0.0f;
}

Projectile::~Projectile()
{
	tex = nullptr;
	// Don't delete tex as it's not owned by this class
}

void Projectile::init(sf::Vector2f _position, float _dir, float _velocity, int _life, sf::Texture* _tex)
{
	life.init(static_cast<float>(_life));
	setSize({15.0f, 15.0f});
	rect.setSize(getSize());
	setPos(_position);
	velocity = _velocity;
	dir = _dir;
	tex = _tex;
	sprite.setTexture(*tex);
}

void Projectile::init(sf::Vector2f _position, float _dir, float _velocity, int _life)
{
	life.init(static_cast<float>(_life));
	//setPos(_position + ut::toVector(10.0f, _dir + 30.0f));
	setPos(_position);
	velocity = _velocity;
	dir = _dir;
}

void Projectile::update(sf::Time& elapsed)
{
	Displayable::update();

	move(ut::toVector(velocity, dir) * elapsed.asMilliseconds());
	setAngle(dir + 90.0f);

	life.add(-elapsed.asMilliseconds());
}

void Projectile::destroy()
{
	life.setEmpty();
}

bool Projectile::isDestroyed() const
{
	return life.isEmpty();
}