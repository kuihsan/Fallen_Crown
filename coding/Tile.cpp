#include "Tile.h"

Tile::Tile(){}

Tile::Tile(int _tile_ID, AssetManager* _am): tile_ID(_tile_ID), am(_am)
{

	tile_shape.setSize(sf::Vector2f(tile_size, tile_size));

	tile_shape.setTexture(&am->tiles);

	int x = tile_size;
	int y = tile_size;
	tile_shape.setTextureRect(sf::IntRect(x, y, tile_size, tile_size));

}

Tile::~Tile()
{
}
