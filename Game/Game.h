#pragma once

#define GOD_MODE 1

#include <SFML/Graphics.hpp>
#include <vector>

#include "Character.h"
#include "Projectile.h"
#include "TextureManager.h"
#include "Pointer.h"
#include "FloatingText.h"

constexpr float PLAYER_SPEED = 0.08f;
constexpr float LVL_X_LIMIT = 2000.0f;
constexpr float LVL_Y_LIMIT = 2000.0f;

class Game
{
public:
	Game();
	~Game();

	bool init();
	void run();

private:
	sf::RenderWindow window;
	sf::View view;
	Character player;
	Pointer cursor;

};