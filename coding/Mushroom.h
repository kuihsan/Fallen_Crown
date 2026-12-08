#pragma once
#include "Enemy.h"

class Mushroom : public Enemy
{
public:
	Mushroom(AssetManager* assetManager, sf::Vector2f pos);
	virtual ~Mushroom();
	
	const int type = 0;
	int mushroomSpeed = 3;
	
	void updateTexture() override;
};

