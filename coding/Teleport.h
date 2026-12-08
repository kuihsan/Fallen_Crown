#pragma once
#include "AssetManager.h"

class Teleport
{
public:
	Teleport();
	Teleport(AssetManager* assetManager);
	~Teleport();

	void setPosition(sf::Vector2f pos);
	sf::Sprite currentSprite;
	void update();

private:
	void updateTexture();
	AssetManager* am;
	int animIndex = 0;
};
