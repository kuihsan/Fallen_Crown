#include "Coin.h"
#include "GameConfig.h"

int Coin::count = 0;

Coin::Coin(){}

Coin::Coin(AssetManager* assetManager, sf::Vector2f pos): am(assetManager)
{

	currentSprite.setTexture(am->coins.at(count));

	currentSprite.setTextureRect(sf::IntRect(0, 0, am->coins.at(0).getSize().x / NUMBER_OF_TILES, am->coins.at(0).getSize().y));

	currentSprite.setOrigin((am->coins.at(0).getSize().x / NUMBER_OF_TILES) / 2, (am->coins.at(0).getSize().y) / 2);

	currentSprite.setPosition(pos.x+32, pos.y+32);

	type = count;

	count++;
}

Coin::~Coin()
{
}

void Coin::update()
{
	updateTexture();
}

void Coin::updateTexture()
{

	if (currentAnimDelay >= ANIM_DELAY)
	{

		currentSprite.setTextureRect
		(sf::IntRect(currentAnimIndex *(am->coins.at(0).getSize().x / NUMBER_OF_TILES),
			0,
			am->coins.at(0).getSize().x / NUMBER_OF_TILES,
			am->coins.at(0).getSize().y));

		currentAnimIndex++;

		if (currentAnimIndex >= NUMBER_OF_TILES) currentAnimIndex = 0;
		currentAnimDelay = 0;
	}
	else currentAnimDelay++;
}

void Coin::resetStatics()
{
	count = 0;
}
