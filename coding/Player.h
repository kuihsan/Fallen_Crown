#pragma once
#include "AssetManager.h"
#include <SFML/Graphics.hpp>
#include "Hitbox.h"
#include <iostream>

class Screen_1;

class Player
{
public:
	Player(AssetManager* assetManager);
	Player(const Player& p);
	~Player();
	
	void update(Screen_1& screen);

	Hitbox hitbox;
	AssetManager* am;
	sf::Sprite currentSprite;
	
	bool isFlipped = false;
	bool killed = false;
	double xSpeed = 0;
	double ySpeed = 0;
	double gravity = 120;
	bool casting = false;
	int animIndex = 0;
	int animCount = 0;

private:
	void flipCorrect();
	void updateTexture();
	void updateCurrentTiles(Screen_1& screen);
	void checkMapCollisionX(Screen_1& screen);
	void checkMapCollisionY(Screen_1& screen);
	void checkOutOfBounds(Screen_1& screen);
	void animDeath();
	void checkDamage(Screen_1& screen);
	void checkCoin(Screen_1& screen);
	void checkTeleport(Screen_1& screen);
	void moveX(Screen_1& screen);
	void moveY(Screen_1& screen);
	
	int currentTileXLeft;
	int currentTileXRight;
	int currentTileYTop;
	int currentTileYBottom;
};


