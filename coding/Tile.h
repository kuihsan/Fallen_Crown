#pragma once
#include <SFML/Graphics.hpp>
#include "AssetManager.h"

class Tile
{
public:
	Tile();
	Tile(int tileID, AssetManager* assetManager);
	~Tile();
	
	int tileID;
	sf::RectangleShape tileShape;
	int tileSize;
	AssetManager* am;
};
