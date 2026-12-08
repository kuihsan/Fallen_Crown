#pragma once
#include "Tile.h"
#include <vector>
#include <iostream>

class Map : public sf::Drawable, public sf::Transformable
{
public:
	bool load(const std::string& tileset, sf::Vector2u tileSize, std::vector<int> tiles, unsigned int width, unsigned int height);
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;

	int mapWidth;
	int mapHeight;

	sf::VertexArray vertices;
	sf::Texture tileset;
};

