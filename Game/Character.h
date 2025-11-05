#pragma once

#include "Mover.h"
#include <SFML/Graphics.hpp>

class Character : public Mover
{
public:
	Character();
	~Character();

	void update(sf::Time& elapsed);

	void setFull(int health = 15) { hp.setTot(health); hp.setFull(); }
	void damage(int dmg) { hp.add(-dmg); }
	void heal(int amount) { hp.add(amount); }
	int getHp() const { return hp.get(); }
	int getTotHp() const { return hp.getTot(); }
	bool isDead() const { return hp.isEmpty(); }
	void setCoolDown(float amount) { coolDown.setTot(amount); }
	float getCoolDown() const { return coolDown.getTot(); }
	bool useDmg() { if (coolDown.isFull()) { coolDown.setEmpty(); return true; } return false; }
	void setDmg(int newDmg) { dmg = newDmg; }
	int getDmg() const { return dmg; }

private:
	int dmg = 5;
	Counter hp;
	Counter coolDown;
};