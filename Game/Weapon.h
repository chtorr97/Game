#pragma once

class Weapon
{
public:
	Weapon();
	~Weapon();

private:
	int damage;
	int coolDown;
	float speed;
};