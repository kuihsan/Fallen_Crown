#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <vector>
#include "GameConfig.h"

class AssetManager
{
public:
	AssetManager();
	~AssetManager();
	
	// Getters for screen configuration
	int getScreenWidth() const { return GameConfig::SCREEN_WIDTH; }
	int getScreenHeight() const { return GameConfig::SCREEN_HEIGHT; }
	int getStatusBarHeight() const { return GameConfig::STATUS_BAR_HEIGHT; }
	int getTileSize() const { return GameConfig::TILE_SIZE; }
	int getMapWidth() const { return mapX; }
	int getMapHeight() const { return mapY; }
	double getSecondsPerFrame() const { return GameConfig::SECONDS_PER_FRAME; }

	// View management
	sf::View* view;
	sf::View* menuView;
	sf::View* statView;

	// Texture access
	sf::Texture tiles;
	sf::Texture backTex;
	sf::Sprite backSprite;

	sf::Texture playerIdle;
	sf::Texture jumpFall;
	std::vector<sf::Texture> run;
	std::vector<sf::Texture> casting;
	std::vector<sf::Texture> playerDie;

	std::vector<sf::Texture> enemy1Idle;
	sf::Texture enemy1Hit;
	std::vector<sf::Texture> enemy2;

	std::vector<sf::Texture> coins;
	std::vector<sf::Texture> teleport;

	// Font and text
	sf::Font font1;
	sf::Text headline;
	sf::Text text2;

	// Map data
	std::vector<sf::Image> maps;
	sf::Image mapBack;

	// Sound effects
	sf::SoundBuffer buffGameover;
	sf::Sound soundGameover;
	
	sf::SoundBuffer buffDeath;
	sf::Sound soundDeath;
	
	sf::SoundBuffer buffFall;
	sf::Sound soundFall;
	
	sf::SoundBuffer buffTele;
	sf::Sound soundTele;
	
	sf::SoundBuffer buffSpell;
	sf::Sound soundSpell;
	
	sf::SoundBuffer buffMonster;
	sf::Sound soundMonster;
	
	sf::SoundBuffer buffCoin;
	sf::Sound soundCoin;
	
	sf::SoundBuffer buffJump;
	sf::Sound soundJump;
	
	sf::Music music1;

private:
	int mapX;
	int mapY;
};


