#include "Counter.h"

Counter::Counter()
{
	part = 0.0f;
	tot = 100.0f;
}

Counter::Counter(float _tot)
{
	part = 0.0f;
	tot = _tot;
}

void Counter::init(float _tot)
{
	tot = _tot;
	part = tot;
}

void Counter::add(float amount)
{
	part += amount;
}

void Counter::addPerc(float amount)
{
	part += tot * amount / 100;
}

void Counter::set(float amount)
{
	part = amount;
}

float Counter::get() const
{
	return part;
}

float Counter::getPerc() const
{
	return part * 100.0f / tot;
}

void Counter::setPerc(float amount)
{
	part = tot * amount / 100.0f;
}

void Counter::setTot(float _tot)
{
	tot = _tot;
}

float Counter::getTot() const
{
	return tot;
}

void Counter::loop()
{
	while (isFull())
		part -= tot;
}

void Counter::setFull()
{
	part = tot;
}

void Counter::setEmpty()
{
	part = 0.0f;
}

bool Counter::isFull() const
{
	return part >= tot;
}

bool Counter::isEmpty() const
{
	return part <= 0.0f;
}