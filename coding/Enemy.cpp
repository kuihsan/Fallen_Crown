#include "Enemy.h"
#include "Screen_1.h"
#include "GameConfig.h"

Enemy::Enemy(AssetManager* assetManager, sf::Vector2f(pos)): am(assetManager)
{
	currentSprite.setPosition(pos);
	currentSprite.setScale(0.1, 0.1);
}

void Enemy::flipCorrect()
{
	if (xSpeed > 0 && isFlipped)
	{
		isFlipped = !isFlipped;
		auto rect = currentSprite.getTextureRect();
		rect.left = rect.width;
		rect.width = -rect.width;
		currentSprite.setTextureRect(rect);
	}
	else if (xSpeed < 0 && !isFlipped)
	{
		isFlipped = !isFlipped;

		auto rect = currentSprite.getTextureRect();
		rect.left = 0;
		rect.width = -rect.width;
		currentSprite.setTextureRect(rect);
	}
}

void Enemy::update(Screen_1& screen)
{

	ySpeed += (gravity*GameConfig::SECONDS_PER_FRAME);

	if(!killed) flipCorrect();

	updateCurrentTiles(screen);
	if(!killed) checkMapCollisionX(screen);
	moveX(screen);
	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);
	updateCurrentTiles(screen);
	checkMapCollisionY(screen);
	moveY(screen);
	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);

	updateTexture();
}

void Enemy::updateCurrentTiles(Screen_1& screen)
{
	currentTileXLeft = (((hitbox.getGlobalBounds().left) - screen.map.getPosition().x) / GameConfig::TILE_SIZE);
	currentTileXRight = (((hitbox.getGlobalBounds().left + hitbox.getGlobalBounds().width) - screen.map.getPosition().x) / GameConfig::TILE_SIZE);
	currentTileYTop = (((hitbox.getGlobalBounds().top) - screen.map.getPosition().y) / GameConfig::TILE_SIZE);
	currentTileYBottom = (((hitbox.getGlobalBounds().top + hitbox.getGlobalBounds().height) - screen.map.getPosition().y) / GameConfig::TILE_SIZE);
}

void Enemy::moveX(Screen_1& screen)
{
	currentSprite.move(xSpeed, 0);
}

void Enemy::moveY(Screen_1& screen)
{
	currentSprite.move(0, ySpeed);
}

void Enemy::checkMapCollisionX(Screen_1& screen)
{

	if (!screen.checkMapVoid(currentTileXRight, currentTileYBottom) ||
		 screen.checkMapVoid(currentTileXRight, currentTileYBottom + 1))
	{
		xSpeed *= -1;
	}

	else if (xSpeed < 0)
	{
		if (!screen.checkMapVoid(currentTileXLeft, currentTileYBottom) ||
			 screen.checkMapVoid(currentTileXLeft, currentTileYBottom +1))
		{
			xSpeed *= -1;
		}
	}
}

void Enemy::checkMapCollisionY(Screen_1& screen)
{

	if (ySpeed > 0)
	{
		for (int i = currentTileXLeft; i <= currentTileXRight; i++)
		{
			if (!screen.checkMapVoid(i, currentTileYBottom + 1))
			{
				double dist_to_obstacle = screen.getCoordOfTile(i, currentTileYBottom + 1).y - (hitbox.getGlobalBounds().top + hitbox.getGlobalBounds().height);
				ySpeed = (ySpeed < dist_to_obstacle) ? ySpeed : (dist_to_obstacle - 1);
				if (dist_to_obstacle < 2) ySpeed = 0;
			}
		}
	}

	else if (ySpeed < 0)
	{
		for (int i = currentTileXLeft; i <= currentTileXRight; i++)
		{
			if (!screen.checkMapVoid(i, currentTileYTop - 1))
			{
				double dist_to_obstacle = screen.getCoordOfTile(i, currentTileYTop - 1).y + GameConfig::TILE_SIZE - (hitbox.getGlobalBounds().top);
				ySpeed = (ySpeed > dist_to_obstacle) ? ySpeed : (dist_to_obstacle + 1);
			}
		}
	}
}
