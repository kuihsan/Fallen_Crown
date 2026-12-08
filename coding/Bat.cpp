#include "Bat.h"
#include "Screen_1.h"
#include "Mushroom.h"
#include "GameConfig.h"

Bat::Bat(AssetManager* assetManager, sf::Vector2f pos, sf::Vector2i initPos): Enemy(assetManager, pos), initialPos(initPos)
{

	currentSprite.setTexture(am->enemy2[0]);

	xSpeed = batSpeed;
	ySpeed = 0.5;
	hitbox = Hitbox(currentSprite.getGlobalBounds().width, currentSprite.getGlobalBounds().height, 14, 5, 11, 9);

	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);
}

Bat::~Bat()
{
}

void Bat::update(Screen_1& screen)
{

	if(killed) ySpeed += (gravity*GameConfig::SECONDS_PER_FRAME);

	if (!killed) flipCorrect();

	updateCurrentTiles(screen);
	if (!killed) checkMapCollisionX(screen);
	moveX(screen);
	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);
	updateCurrentTiles(screen);
	if(!killed)checkMapCollisionY(screen);
	moveY(screen);
	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);

	updateTexture();
}

void Bat::updateTexture()
{
	if (killed) currentSprite.setRotation(180);
	else
	{
		animCounter++;
		if (animCounter > maxAnimDelay)
		{

			currentSprite.setTexture(am->enemy2[animIndex]);
			animIndex++;
			animIndex %= 8;

			animCounter = 0;
		}
	}
}

void Bat::flipCorrect()
{
	if (xSpeed < 0 && isFlipped)
	{

		isFlipped = !isFlipped;
		auto rect = currentSprite.getTextureRect();
		rect.left = rect.width;
		rect.width = -rect.width;
		currentSprite.setTextureRect(rect);
	}
	else if (xSpeed > 0 && !isFlipped)
	{

		isFlipped = !isFlipped;
		auto rect = currentSprite.getTextureRect();
		rect.left = 0;
		rect.width = -rect.width;
		currentSprite.setTextureRect(rect);
	}
}

void Bat::checkMapCollisionX(Screen_1& screen)
{

	if (xSpeed > 0)
	{
		if (!screen.checkMapVoid(currentTileXRight, currentTileYBottom) ||
			currentTileXRight - initialPos.x >= limits.x)
		{
			xSpeed *= -1;
		}
	}

	else if (xSpeed < 0)
	{
		if (!screen.checkMapVoid(currentTileXLeft, currentTileYBottom) ||
			abs(currentTileXLeft - initialPos.x) >= limits.x)
		{
			xSpeed *= -1;
		}
	}
}

void Bat::checkMapCollisionY(Screen_1& screen)
{

	if (ySpeed > 0)
	{

		if (!screen.checkMapVoid(currentTileXRight, currentTileYBottom) ||
			abs(currentTileYBottom - initialPos.y) >= limits.y)
		{
			ySpeed *= -1;
		}
	}

	else if (ySpeed < 0)
	{
		if (!screen.checkMapVoid(currentTileXLeft, currentTileYTop) ||
			abs(currentTileYTop - initialPos.y) >= limits.y)
		{

			ySpeed *= -1;
		}
	}
}
