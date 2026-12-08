#include "Tile.h"
#include "GameConfig.h"

Tile::Tile(){}

Tile::Tile(int _tileID, AssetManager* assetManager): tileID(_tileID), am(assetManager)
{

	tileShape.setSize(sf::Vector2f(GameConfig::TILE_SIZE, GameConfig::TILE_SIZE));

	tileShape.setTexture(&am->tiles);

	int x = GameConfig::TILE_SIZE;
	int y = GameConfig::TILE_SIZE;
	tileShape.setTextureRect(sf::IntRect(x, y, GameConfig::TILE_SIZE, GameConfig::TILE_SIZE));

}

Tile::~Tile()
{
}
