#pragma once
#include <SFML/Graphics.hpp>
#include "Hitbox.h"
#include "AssetManager.h"

class Screen_1;

class Enemy
{
public:
	Enemy(AssetManager* assetManager, sf::Vector2f pos);
	virtual ~Enemy() = default;
	
	virtual void update(Screen_1& screen);

	Hitbox hitbox;
	sf::Sprite currentSprite;
	bool isFlipped = true;
	AssetManager* am;
	
	double xSpeed = 0;
	double ySpeed = 0;
	double yAcc = 0;
	double gravity = 120;
	double xAcc = 0;
	bool killed = false;
	
	int animIndex = 0;
	int animCounter = 0;
	int maxAnimDelay = 3;

protected:
	virtual void flipCorrect();
	virtual void updateTexture() = 0;
	virtual void updateCurrentTiles(Screen_1& screen);
	virtual void checkMapCollisionX(Screen_1& screen);
	virtual void checkMapCollisionY(Screen_1& screen);
	virtual void moveX(Screen_1& screen);
	virtual void moveY(Screen_1& screen);
	
	int currentTileXLeft;
	int currentTileXRight;
	int currentTileYTop;
	int currentTileYBottom;
};

