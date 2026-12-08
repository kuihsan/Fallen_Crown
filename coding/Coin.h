#pragma once
#include <SFML/Graphics.hpp>
#include "AssetManager.h"

class Coin
{
public:
	Coin();
	Coin(AssetManager* assetManager, sf::Vector2f pos);
	~Coin();

	sf::Sprite currentSprite;
	
	void update();
	void resetStatics();
	int getType() { return type; }
	
private:
	static int count;
	int type;
	static constexpr int NUMBER_OF_TILES = 5;
	static constexpr int ANIM_DELAY = 4;
	
	int currentAnimIndex = 0;
	int currentAnimDelay = 0;

	void updateTexture();
	AssetManager* am;
};

