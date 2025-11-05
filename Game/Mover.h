#pragma once

#include "Animation.h"
#include <SFML/Graphics.hpp>
#include <vector>

inline constexpr float SEEK_MOVER = 0.3f;

class Mover : public Animation
{
public:
	Mover();
	Mover(float _maxSpeed);

	~Mover();

	void init(sf::Vector2f _position, Animator _animator);

	void update(sf::Time& elapsed);
	void addForce(sf::Vector2f force);
	void addForce(float x, float y);
	void look(sf::Vector2f target, sf::Time elapsed = sf::milliseconds(1));
	void look(float angle, sf::Time elapsed = sf::milliseconds(1));
	void moveFwd();
	void seek(sf::Vector2f target);
	void seek(const Mover& target);
	void steerSeek(sf::Vector2f target);
	void steerSeek(const Mover& target);
	void wander();
	void arrive(sf::Vector2f target, float range = 100.0f);
	void arrive(const Mover& target, float range = 100.0f);
	void steerArrive(sf::Vector2f target, float range = 100.0f);
	void steerArrive(const Mover& target, float range = 100.0f);
	void evade(sf::Vector2f target);
	void evade(const Mover& target);
	void steerEvade(sf::Vector2f target);
	void steerEvade(const Mover& target);
	void separate(std::vector<Mover>* group, float separation = 150.0f);
	void cohesion(std::vector<Mover>* group, float force);
	void align(std::vector<Mover>* group, float radius = 500.0f, sf::Time elapsed = sf::milliseconds(1));
	void speedMod(float amount);

	sf::Vector2f getVelocity() const { return velocity; }
	sf::Vector2f getAcceleration() const { return acceleration; }
	float getMaxSpeed() const { return maxSpeed; }
	void setMaxSpeed(float _maxSpeed) { maxSpeed = _maxSpeed; }
	float getAngularVelocity() const { return aVelocity; }
	void setAngularVelocity(float angularVelocity) { aVelocity = angularVelocity; }
	float getSpeedModifier() const { return speedModifier; }
	void setSpeedModifier(float speedMod) { speedModifier = speedMod; }

private:
	sf::Vector2f velocity;
	sf::Vector2f acceleration;
	float maxSpeed;
	float maxForce;
	float aVelocity = 1.5f;
	float speedModifier = 1.0f;
};