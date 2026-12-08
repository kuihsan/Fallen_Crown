#include "Screen_1.h"
#include "GameConfig.h"

Screen_1::Screen_1(AssetManager* assetManager) : am(assetManager), player(assetManager), statusBar(assetManager), menu(assetManager), highscore(assetManager), teleport(assetManager)

{
	initLevel();
	initBackground();
}

void Screen_1::reset()
{
	levelCleared = false;
	gameOverDelay = 120;
	statusBar.time = 300;
	player = Player(am);
	player.update(*this);

	Coin c;
	c.resetStatics();
	foundCoins.clear();

	initLevel();
	initBackground();

	if(currentLevel == 0)
	am->view->setCenter(GameConfig::SCREEN_WIDTH/2 , GameConfig::SCREEN_HEIGHT/2 );

	else am->view->setCenter(player.currentSprite.getGlobalBounds().left, GameConfig::SCREEN_HEIGHT / 2);

}

Screen_1::~Screen_1()
{
}

int Screen_1::Run(sf::RenderWindow& window)
{
	bool pause = false;
	while (true)
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
				return 0;
			}
			if (event.type == sf::Event::KeyPressed)
			{
				switch (event.key.code)
				{
				case sf::Keyboard::Escape:
					if(showMenu) showMenu = true;
					else if (showScores)
					{
						showScores = false;
						showMenu = true;
					}
					else showMenu = true;
					break;
				case sf::Keyboard::W:
				{
					if (showMenu)
						menu.update('u');
					break;
				}
				case sf::Keyboard::S:
					if (showMenu)
						menu.update('d');
					break;
				case sf::Keyboard::Enter:
					if (showMenu)
						menu.doAction(*this);
					else if (showScores)
					{
						showScores = false;
						showMenu = true;
					}
					break;
				case sf::Keyboard::D:
					if (showMenu || showScores) break;
					moveLeft = false;
					moveRight = true;
					break;
				case sf::Keyboard::A:
					if (showMenu || showScores) break;
					moveRight = false;
					moveLeft = true;
					break;
				case sf::Keyboard::Space:
					if (showMenu || showScores) break;
					if (player.ySpeed == 0)
					{
						am->soundJump.play();
						player.ySpeed = -35;
					}
					break;
				case sf::Keyboard::P:
					if (showMenu || showScores) break;
					pause = !pause;
					break;
				case sf::Keyboard::J:
					if (showMenu || showScores) break;
					spellCasted(false, false);
					break;
				}
			}
			if (event.type == sf::Event::KeyReleased)
			{
				switch (event.key.code)
				{
				case sf::Keyboard::D:
					moveRight = false;
					break;
				case sf::Keyboard::A:
					moveLeft = false;
					break;
				}
			}
		}

		if (exitGame)
		{
			return 0;
		}
		if (player.killed)
		{
			moveLeft = false;
			moveRight = false;

			if (gameOverDelay == 0)
			{
				statusBar.lives--;
				Coin c;
				c.resetStatics();
				if (statusBar.lives < 0)
				{
					highscore.save(statusBar.points);
					return 2;
				}
				reset();
			}
			if(gameOverDelay > 0) gameOverDelay--;

		}
		if (levelCleared)
		{
			moveLeft = false;
			moveRight = false;

			if (gameOverDelay == 0 && statusBar.time == 0)
			{
				if(currentLevel < GameConfig::NUMBER_OF_LEVELS) currentLevel++;
				else
				{
					Coin c;
					c.resetStatics();
					endMaster = std::chrono::high_resolution_clock::now();
					auto seconds = std::chrono::duration_cast<std::chrono::seconds>(endMaster - masterClock);
					highscore.save(statusBar.points);
					return 2;
				}
				reset();
			}
			if(gameOverDelay > 0) gameOverDelay--;

		}
		if (moveLeft)
		{
			player.xSpeed = -15;
		}
		else if (moveRight)
		{
			player.xSpeed = 15;
		}
		else player.xSpeed = 0;

		t1 = std::chrono::high_resolution_clock::now();
		auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t2);
		if (milliseconds.count() > GameConfig::MILLIS_PER_FRAME)
		{
			if (!pause)
			{

				if(!showMenu && !showScores) player.update(*this);
				for (auto& i : enemies) i->update(*this);
				for (auto& i : spells) i.update();
				for (auto& i : coins) i.update();
				teleport.update();
				am->backSprite.setPosition(am->view->getCenter().x - am->view->getSize().y, 0);
				checkSpellOutOfView(window);
				checkSpellHitEnemy();
				deleteEnemies();
				statusBar.update(*this);
				if (drawHeaderCount > 0) drawHeaderCount--;
			}
			t2 = std::chrono::high_resolution_clock::now();

		}

		window.clear();
		window.setView(*am->view);
		window.draw(am->backSprite);
		window.draw(backMap);
		window.draw(map);
		for (auto i : coins) window.draw(i.currentSprite);
		window.draw(teleport.currentSprite);
		if(!showMenu && !showScores) window.draw(player.currentSprite);
		for (const auto& i : enemies)
		{
			window.draw(i->currentSprite);
		}
		for (auto i : spells) window.draw(i);

		if (drawHeaderCount != 0) window.draw(headline);

		if (showMenu)
		{
			window.setView(*am->menuView);
			menu.draw(window);
		}
		else if (showScores)
		{
			window.setView(*am->menuView);
			highscore.draw(window);
		}
		else
		{
			window.setView(*am->statView);
			statusBar.draw(window);
		}

		window.display();
	}
}

void Screen_1::initBackground()
{
	int id = -1;
	currentBackgroundData.clear();

	for (int i = 0; i < am->mapBack.getSize().y; i++)
	{
		for (int j = 0; j < am->mapBack.getSize().x; j++)
		{
			currentBackgroundData.push_back(id);
		}
	}

	backMap.load("Image/Tiles_64x64.png",
				sf::Vector2u(GameConfig::TILE_SIZE, GameConfig::TILE_SIZE),
				currentBackgroundData,
				am->mapBack.getSize().x,
				am->mapBack.getSize().y);
}

void Screen_1::initLevel()
{

	int id = 0;
	currentLevelData.clear();
	coins.clear();
	enemies.clear();

	std::cout << "Start" << std::endl;

	for (int i = 0; i < am->maps[currentLevel].getSize().y; i++)
	{
		for (int j = 0; j < am->maps[currentLevel].getSize().x; j++)
		{
			sf::Color c = am->maps[currentLevel].getPixel(j, i);

			if (c == sf::Color(0x4CFF00FF))
			{
				id = 12;
			}
			else if (c == sf::Color(0x7F6A00FF))
			{
				id = -1;
				enemies.emplace_back(std::make_unique<Mushroom>(am, getCoordOfTile(j, i)));
			}
			else if (c == sf::Color(0x0094FFFF))
			{
				id = -1;
				enemies.emplace_back(std::make_unique<Bat>(am, getCoordOfTile(j, i), sf::Vector2i(j, i)));
			}
			else if (c == sf::Color(0x00FFFFFF))
			{
				id = -1;
				Coin c(am, getCoordOfTile(j, i));
				coins.push_back(c);
			}
			else if (c == sf::Color(0xFF6A00FF))
			{
				id = -1;
				teleport.setPosition(getCoordOfTile(j, i));
			}
			else { id = -1; }

			currentLevelData.push_back(id);
		}
	}

	map.load("Image/Tiles_64x64.png",
			sf::Vector2u(GameConfig::TILE_SIZE, GameConfig::TILE_SIZE),
			currentLevelData,
			am->maps[currentLevel].getSize().x,
			am->maps[currentLevel].getSize().y);
}

bool Screen_1::checkMapVoid(int x, int y)
{
	if (x < 0 || x >= map.mapWidth || y < 0 || y >= map.mapHeight)
	return true;
	return (currentLevelData.at(y*map.mapWidth + x) == -1);
}

sf::Vector2f Screen_1::getCoordOfTile(int x, int y)
{
	return sf::Vector2f((x * GameConfig::TILE_SIZE) + map.getPosition().x,

						 y*GameConfig::TILE_SIZE + map.getPosition().y);

}

void Screen_1::spellCasted(bool up, bool down)
{
	am->soundSpell.play();
	player.casting = true;
	player.animIndex = 0;
	auto playerRect = player.currentSprite.getGlobalBounds();
	Spell b(player.currentSprite.getGlobalBounds(), !player.isFlipped, up, down);

	spells.push_back(b);

}

void Screen_1::checkSpellHitEnemy()
{
	for (auto s = begin(spells); s != end(spells);)
	{
		for (auto e = begin(enemies); e != end(enemies);)
		{
			if (s->getGlobalBounds().intersects((*e)->hitbox.getGlobalBounds()) && !(*e)->killed)
			{
				am->soundMonster.play();
				(*e)->ySpeed = - 15;

				if ((s->speed.x < 0 && (*e)->xSpeed > 0) || s->speed.x > 0 && (*e)->xSpeed < 0)
				(*e)->xSpeed *= -1;
				(*e)->killed = true;

				s = spells.erase(s);
				statusBar.points += statusBar.MONSTER_POINT;
				if (s == end(spells)) return;
			}
			e++;
		}
		s++;
	}
}

void Screen_1::deleteEnemies()
{
	for (auto e = enemies.begin(); e != enemies.end();)
	{
		if ((*e)->ySpeed == 0 && (*e)->killed) e = enemies.erase(e);
		else e++;
	}
}

void Screen_1::checkSpellOutOfView(sf::RenderWindow& window)
{

	for (auto s = begin(spells); s != end(spells);)
	{
		auto s_pos = window.mapCoordsToPixel(s->getPosition(), *am->view);
		if (s_pos.x < 0 || s_pos.x > GameConfig::SCREEN_WIDTH)
		{
			s = spells.erase(s);
		}
		else
		{
			s++;
		}
	}

}