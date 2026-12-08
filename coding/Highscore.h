#pragma once
#include <SFML/Graphics.hpp>
#include <fstream>
#include "AssetManager.h"

class Highscore : public sf::RectangleShape
{
public:
	Highscore(AssetManager* assetManager);
	~Highscore();
	
	AssetManager* am;
	
	int highscore;
	int recordTime;
	int minutes;
	int seconds;
	
	sf::FloatRect rect;
	std::vector<std::string> strings;
	std::vector<sf::Text> texts;
	
	void load();
	void save(int score);
	void draw(sf::RenderWindow& window);
};

