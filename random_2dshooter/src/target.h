#pragma once
#include "raylib.h"
#include <concepts>
#include <iostream>

constexpr int screenWidth = 1920;
constexpr int screenHeight = 1080;

class Target{
protected:
	int health, radius;
	Vector2 pos;
	Vector2 velocity;

public:
	Target(int, int);

	int getHealth() const {
		return health;
	}

	void reduceHealth(){
		if(health > 0)
			health--;
	}

	Vector2 getPos() const {
		return pos;
	}

	int getRad() const {
		return radius;
	}

	virtual void setPos() = 0;
	virtual void move() = 0;
};

// i know i could've created a setPos() in Target itself
// but i desperately needed something to make Target abstract lol

class Red : public Target{
public:
	Red();
	void setPos();
	void move();
	bool specialAbility = false;
private:
	void move_special();
};

class Brown: public Target{
public:
	Brown();
	void setPos();
	void move();
};

class Black: public Target{
private:
	void move_special();
public:
	Black();
	void setPos();
	void move();
	bool specialAbility = false;
};

