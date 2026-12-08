#pragma once
#include "cScreen.h"
#include "Map.h"
#include "GameConfig.h"
#include <chrono>
#include <fstream>
#include <memory>
#include "Player.h"
#include "Spell.h"
#include "Enemy.h"
#include "Coin.h"
#include "Teleport.h"
#include "Status_bar.h"
#include "Menu.h"
#include "Highscore.h"
#include "Mushroom.h"
#include "Bat.h"

class Screen_1 : public cScreen
{
public:
	Screen_1(AssetManager* assetManager);
	~Screen_1();
	
	int Run(sf::RenderWindow& window) override;
	bool checkMapVoid(int x, int y);
	sf::Vector2f getCoordOfTile(int x, int y);
	void reset();
	
	// Public game state for other classes to access
	bool showMenu = true;
	bool showScores = false;
	bool levelCleared = false;
	bool exitGame = false;
	int currentLevel = 0;
	int gameOverDelay = GameConfig::GAME_OVER_DELAY;
	
	// Assets and managers
	AssetManager* am;
	Status_bar statusBar;
	Menu menu;
	Highscore highscore;
	Player player;
	Map map;
	Map backMap;
	Teleport teleport;
	
	// Game objects
	std::vector<std::unique_ptr<Enemy>> enemies;
	std::vector<Spell> spells;
	std::vector<Coin> coins;
	std::vector<int> foundCoins;
	std::vector<int> currentLevelData;
	std::vector<int> currentBackgroundData;
	
	// Timing
	std::chrono::time_point<std::chrono::high_resolution_clock> masterClock;
	std::chrono::time_point<std::chrono::high_resolution_clock> endMaster;
	std::chrono::time_point<std::chrono::high_resolution_clock> t1;
	std::chrono::time_point<std::chrono::high_resolution_clock> t2;
	
	// Input state
	bool moveLeft = false;
	bool moveRight = false;
	
	// UI
	int drawHeaderCount = 0;
	sf::Text headline;

private:
	// Private methods
	void initLevel();
	void initBackground();
	void spellCasted(bool up, bool down);
	void deleteEnemies();
	void checkSpellHitEnemy();
	void checkSpellOutOfView(sf::RenderWindow& window);
};


