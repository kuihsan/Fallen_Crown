#include "Mushroom.h"
#include "GameConfig.h"

Mushroom::Mushroom(AssetManager* _am, sf::Vector2f pos): Enemy(_am, pos)
{
	currentSprite.setTexture(am->enemy1Idle[0]);
	xSpeed = mushroomSpeed;
	hitbox = Hitbox(currentSprite.getGlobalBounds().width, currentSprite.getGlobalBounds().height, 5, 5);
	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);
}

Mushroom::~Mushroom()
{
}

void Mushroom::updateTexture()
{
	if (killed)
		currentSprite.setTexture(am->enemy1Hit);
	else
	{
		animCounter++;
		if (animCounter > maxAnimDelay)
		{
			currentSprite.setTexture(am->enemy1Idle[animIndex]);
			animIndex++;
			animIndex %= 8;
			animCounter = 0;
		}
	}
}
