#include "Game.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>

Game::Game()
{
}

Game::~Game()
{
}

bool Game::init()
{
	window.create(sf::VideoMode(800, 800), "ZOMBIEEE!! AAGAHRG!!1!!!!!1!", sf::Style::Fullscreen);
	view.setSize(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
	window.setView(view);
	window.setVerticalSyncEnabled(true);
	window.setMouseCursorVisible(false);
	//window.setFramerateLimit(10);
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	cursor.init(&window, &view, &player);
	cursor.setLimit({2000.0f, 2000.0f});
	return true;
}

void Game::run()
{
	TextureManager texManager;
	texManager.add("player", "bumbum.png"); //64x64
	texManager.add("grass", "grass.png"); //32x32
	texManager.add("bullet", "bullet.png"); //15x15
	texManager.add("zombie", "zombies.png"); //64x64

	sf::Sprite grass;
	grass.setTextureRect(sf::IntRect(0, 0, 2000, 2000));
	texManager.get("grass")->setRepeated(true);
	grass.setTexture(*texManager.get("grass"));

	sf::Font f;
	f.loadFromFile("BAUHS93.TTF");

	sf::Text life;
	life.setFont(f);
	life.setFillColor(sf::Color::Red);
	life.setPosition(view.getCenter() - view.getSize() / 2.f + sf::Vector2f(10.0f, 10.0f));
	life.setCharacterSize(30);

	std::vector<FloatingText> vt;

	FloatingText t;

	t.init("DEAD", 1000.0f, 0.05f);
	t.setFont(f);
	t.setSize(20);
	t.setColor(sf::Color::Red);

	player.setMaxSpeed(0.8f);
	player.init({1000.0f, 1000.0f}, Animator(100, {0.0f, 0.0f}, {64.0f, 64.0f}, texManager.get("player"), {4, 1}));
	player.setCoolDown(500.0f);
	player.setFull(30);

	int points = 0;
	bool lvlUp = false;
	int lvl = 1;

	life.setString("HP: " + player.getHp());

	Character zombie, boomer, dog, vomit;

	zombie.init({0.0f, 0.0f}, Animator(130, {0.0f, 3.0f * 64.0f}, {64.0f, 64.0f}, texManager.get("zombie"), {4, 1}));
	zombie.setDmg(5);
	zombie.setMaxSpeed(0.057f);
	zombie.setFull(15);
	zombie.setCoolDown(600.0f);

	boomer.init({0.0f, 0.0f}, Animator(130, {0.0f, 0.0f * 64.0f}, {64.0f, 64.0f}, texManager.get("zombie"), {4, 1}));
	boomer.setDmg(10);
	boomer.setMaxSpeed(0.04f);
	boomer.setFull(20);
	boomer.setCoolDown(1200.0f);

	dog.init({0.0f, 0.0f}, Animator(130, {0.0f, 1.0f * 64.0f}, {64.0f, 64.0f}, texManager.get("zombie"), {4, 1}));
	dog.setDmg(5);
	dog.setMaxSpeed(0.1f);
	dog.setFull(8);
	dog.setCoolDown(300.0f);

	vomit.init({0.0f, 0.0f}, Animator(130, {0.0f, 2.0f * 64.0f}, {64.0f, 64.0f}, texManager.get("zombie"), {4, 1}));
	vomit.setDmg(15);
	vomit.setMaxSpeed(0.07f);
	vomit.setFull(10);
	vomit.setCoolDown(700.0f);

	std::vector<Character> vz;
	Projectile p;
	p.init({0.0f, 0.0f}, 0.0f, 0.0f, 0, texManager.get("bullet"));

	std::vector<Projectile> vp;

	Counter nextSpawn(100.0f);

	sf::Clock clock;
	sf::Time elapsed;

	int edge;
	int x, y, kind;

	while (window.isOpen())
	{
		elapsed = clock.restart();

		nextSpawn.add(elapsed.asMilliseconds());

		if (nextSpawn.isFull())
		{
			nextSpawn.loop();
			if (vz.size() < lvl * lvl + 5)
			{
				kind = rand() % 4;
				edge = rand() % 4;
				switch (edge)
				{
				case 0:
					x = view.getCenter().x - view.getSize().x;
					y = rand() % 500 - 1000 + view.getCenter().y;
					break;
				case 1:
					x = rand() % 750 - 1500 + view.getCenter().x;
					y = view.getCenter().y - view.getSize().y;
					break;
				case 2:
					x = view.getCenter().x + view.getSize().x;
					y = rand() % 500 - 1000 + view.getCenter().y;
					break;
				case 3:
					x = rand() % 750 - 1500 + view.getCenter().x;
					y = view.getCenter().y + view.getSize().y;
					break;
				default:
					break;
				}

				switch (kind)
				{
				case 0: //boomer
					boomer.setPos({static_cast<float>(x), static_cast<float>(y)});
					boomer.randomAnimation();
					vz.push_back(boomer);
					break;
				case 1: //dog
					dog.setPos({static_cast<float>(x), static_cast<float>(y)});
					dog.randomAnimation();
					vz.push_back(dog);
					break;
				case 2: //vomit
					vomit.setPos({static_cast<float>(x), static_cast<float>(y)});
					vomit.randomAnimation();
					vz.push_back(vomit);
					break;
				case 3: //zombie
					boomer.setPos({static_cast<float>(x), static_cast<float>(y)});
					zombie.randomAnimation();
					vz.push_back(zombie);
					break;
				default:
					break;
				}
				zombie.setPos({static_cast<float>(x), static_cast<float>(y)});
				zombie.randomAnimation();
				vz.push_back(zombie);
			}
		}


		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if (event.type == sf::Event::KeyPressed)
			{
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
					window.close();
			}
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
			player.addForce(0.0f, -PLAYER_SPEED);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
			player.addForce(-PLAYER_SPEED, 0.0f);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
			player.addForce(0.0f, PLAYER_SPEED);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
			player.addForce(PLAYER_SPEED, 0.0f);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift))
			player.speedMod(player.getMaxSpeed() * 2.0f);

		if (player.getPos().x + player.getSize().x > LVL_X_LIMIT)
		{
			player.setPos({LVL_X_LIMIT - player.getSize().x - 1.0f, player.getPos().y});
		}
		else if (player.getPos().x - player.getSize().x / 2.0f < 0.0f)
		{
			player.setPos({player.getSize().x / 2.0f + 1.0f, player.getPos().y});
		}

		if (player.getPos().y + player.getSize().y > LVL_Y_LIMIT)
		{
			player.setPos({player.getPos().x, LVL_Y_LIMIT - player.getSize().y - 1.0f});
		}
		else if (player.getPos().y - player.getSize().y / 2.0f < 0.0f)
		{
			player.setPos({player.getPos().x, player.getSize().y / 2.0f + 1.0f});
		}

		for (Projectile& p : vp)
		{
			p.update(elapsed);
		}

		player.look(cursor.getCursor().getPosition(), elapsed);
		player.update(elapsed);

		for (Projectile& p : vp)
		{
			for (Character& z : vz)
			{
				if (p.intersects(&z))
				{
					//z.damage(5);
					p.destroy();
					if (z.isDead())
					{
						t.init("DEAD", z.getPos());
						vt.push_back(t);
					}
					else
					{
						t.init("HIT", z.getPos());
						vt.push_back(t);
					}
				}
			}
		}

		vz.erase(std::remove_if(vz.begin(), vz.end(), [&points, &lvlUp](Character& p) {
			if (p.isDead())
			{
				points++;
				if (points % 5 == 0)
				{
					lvlUp = true;
				}
			} return p.isDead();
		}), vz.end());

		if (lvlUp)
		{
			player.setCoolDown(player.getCoolDown() - player.getCoolDown() * 0.035);
			lvl++;
			t.init("LEVEL UP", player.getPos());
			vt.push_back(t);
			lvlUp = false;
		}

		for (size_t k = 0; k < vz.size(); k++)
		{
			vz[k].look(player.getPos());
			vz[k].moveFwd();
			vz[k].update(elapsed);
		}

		for (Character& z : vz)
		{
			if (z.intersects(&player) && z.useDmg())
			{
				if (!GOD_MODE)
					player.damage(z.getDmg());
				t.init("OUCH", player.getPos());
				vt.push_back(t);
			}
		}

		life.setString("HP: " + std::to_string(player.getHp()) + "\nKILLS: " + std::to_string(points) + "\nLEVEL: " + std::to_string(lvl) + "\nTOTAL ZOMBIES: " + std::to_string(vz.size()) +
			"\nFPS: " + std::to_string(static_cast<int>(1.0f / elapsed.asSeconds())));


		if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
		{
			if (player.useDmg())
			{
				p.init(player.getPos(), player.getAngle() - 90.0f, 1.2f, 2000);
				vp.push_back(p);
			}
		}

		vp.erase(std::remove_if(vp.begin(), vp.end(), [](Projectile& p) {return p.isDestroyed(); }), vp.end());

		cursor.update();
		cursor.setColor(sf::Color::Red);

		life.setPosition(view.getCenter() - view.getSize() / 2.0f);

		//player.look(static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)) + view.getCenter() - view.getSize() / 2.0f);

		for (FloatingText& f : vt)
		{
			f.update(elapsed);
		}

		vt.erase(std::remove_if(vt.begin(), vt.end(), [](FloatingText& f) {return f.isDestroyed(); }), vt.end());

		window.draw(grass);

		for (Projectile& p : vp)
			p.draw(window);

		player.draw(window);

		for (Character& z : vz)
			z.draw(window);

		for (FloatingText& f : vt)
			window.draw(f);

		window.draw(cursor.getCursor());
		window.draw(life);

		if (player.isDead())
		{
			sf::RectangleShape c;
			c.setFillColor(sf::Color::Black);
			c.setSize({2000.0f, 2000.0f});
			c.setPosition({0.0f, 0.0f});
			window.draw(c);
			life.setString("YOU ARE DEAD!");
			life.setFillColor(sf::Color::Red);
			life.setCharacterSize(60);
			sf::FloatRect textRect = life.getLocalBounds();
			life.setOrigin(textRect.left + textRect.width / 2.0f,
				textRect.top + textRect.height / 2.0f);
			life.setPosition(view.getCenter());
			window.draw(life);
		}

		window.display();
		window.clear();
	}
}