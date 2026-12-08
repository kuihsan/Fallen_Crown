#pragma once
#include <SFML/Graphics.hpp>
#include "AssetManager.h"
#include <vector>

class Screen_1;

class Status_bar : public sf::RectangleShape
{
public:
	Status_bar(AssetManager* assetManager);
	~Status_bar();

	AssetManager* am;

	sf::FloatRect barRect;
	int time = 300;
	int points = 0;
	int lives = 3;
	int frameCount = 0;
	
	const int MONSTER_POINT = 50;
	const int COIN_POINT = 100;
	const int TIME_POINT = 10;
	const int CHARACTER_SIZE = 30;
	
	sf::Text timeText;
	sf::Text pointText;
	sf::Text lifeText;
	std::vector<sf::Sprite> coins;

	sf::Sprite figure;
	sf::Sprite figure2;

	void update(Screen_1& screen);
	void draw(sf::RenderWindow& window);
};
