#pragma once

//Perc = %

class Counter
{
public:
	Counter();
	Counter(float _tot);

	void init(float _tot);
	void add(float amount);
	void addPerc(float amount);
	void set(float amount);
	float get() const;
	float getPerc() const;
	void setPerc(float amount);
	void setTot(float _tot);
	float getTot() const;
	void loop();
	void setFull();
	void setEmpty();
	bool isFull() const;
	bool isEmpty() const;

	Counter& operator++() { part++; return *this; }
	Counter& operator--() { part--; return *this; }

private:
	float part;
	float tot;
};