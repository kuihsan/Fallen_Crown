#pragma once
#include "Enemy.h"

class Bat : public Enemy
{
public:
	Bat(AssetManager* assetManager, sf::Vector2f pos, sf::Vector2i initPos);
	virtual ~Bat();
	
	const int type = 1;
	int batSpeed = 3;
	sf::Vector2i initialPos;
	sf::Vector2i limits = sf::Vector2i(10, 1);
	
	void updateTexture() override;
	void update(Screen_1& screen) override;
	void flipCorrect() override;
	void checkMapCollisionY(Screen_1& screen) override;
	void checkMapCollisionX(Screen_1& screen) override;
};

