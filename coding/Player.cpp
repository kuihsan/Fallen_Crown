#include "Player.h"
#include "Screen_1.h"
#include "GameConfig.h"

Player::Player(AssetManager* assetManager): am(assetManager)

{

	currentSprite.setTexture(am->playerIdle);

	currentSprite.setScale(0.2, 0.2);

	currentSprite.setPosition(0, 50);

	hitbox = Hitbox(currentSprite.getGlobalBounds().width, currentSprite.getGlobalBounds().height, 15, 36);

	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);
}

Player::Player(const Player& p): Player(p.am){}

Player::~Player()
{
}

void Player::update(Screen_1& screen)
{

	ySpeed += (gravity*GameConfig::SECONDS_PER_FRAME);

	flipCorrect();
	updateCurrentTiles(screen);
	checkMapCollisionX(screen);
	moveX(screen);
	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);
	updateCurrentTiles(screen);
	checkMapCollisionY(screen);
	moveY(screen);
	hitbox.updatePosition(currentSprite.getGlobalBounds(), isFlipped);

	if (!killed && !screen.exitGame && !screen.levelCleared)
	{

		updateTexture();
		checkOutOfBounds(screen);
		checkDamage(screen);
		checkCoin(screen);
		checkTeleport(screen);
	}

	if(killed) animDeath();

}

void Player::checkOutOfBounds(Screen_1& screen)
{
	auto rect = currentSprite.getGlobalBounds();
	if (rect.top > 20 * 64 || screen.statusBar.time == 0)
	{
		am->soundFall.play();
		if (screen.statusBar.lives == 0) am->soundGameover.play();
		killed = true;
		return;
	}
}

void Player::moveX(Screen_1& screen)
{

	if (((xSpeed > 0 && hitbox.getGlobalBounds().left > am->view->getCenter().x)
		|| (xSpeed < 0 && hitbox.getGlobalBounds().left < am->view->getCenter().x )))
	{
		am->view->move(xSpeed, 0);
		screen.backMap.move(xSpeed*(0.7), 0);
	}

	currentSprite.move(xSpeed, 0);
}

void Player::moveY(Screen_1& screen)
{
	currentSprite.move(0, ySpeed);
}

void Player::checkMapCollisionX(Screen_1& screen)
{

	if (xSpeed > 0)
	{
		for (int i = currentTileYTop; i <= currentTileYBottom; i++)
		{
			if (!screen.checkMapVoid(currentTileXRight + 1, i))
			{
			double dist_to_obstacle = screen.getCoordOfTile(currentTileXRight + 1, i).x -
			(hitbox.getGlobalBounds().left + hitbox.getGlobalBounds().width);
			xSpeed = (xSpeed <= dist_to_obstacle) ? xSpeed : (dist_to_obstacle - 1);
			}
		}
	}

	else if (xSpeed < 0)
	{
		for (int i = currentTileYTop; i <= currentTileYBottom; i++)
		{
			if (!screen.checkMapVoid(currentTileXLeft - 1, i))
			{
				double dist_to_obstacle = screen.getCoordOfTile(currentTileXLeft + -1, i).x + GameConfig::TILE_SIZE - hitbox.getGlobalBounds().left;
				xSpeed = (xSpeed > dist_to_obstacle) ? xSpeed : (dist_to_obstacle + 1);
			}
		}
	}
}

void Player::checkMapCollisionY(Screen_1& screen)
{

	if (ySpeed > 0)
	{
		for (int i = currentTileXLeft; i <= currentTileXRight; i++)
		{
			if (!screen.checkMapVoid(i, currentTileYBottom + 1))
			{
				double dist_to_obstacle = screen.getCoordOfTile(i, currentTileYBottom + 1).y -
				(hitbox.getGlobalBounds().top + hitbox.getGlobalBounds().height);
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
				double dist_to_obstacle = screen.getCoordOfTile(i, currentTileYTop - 1).y +
				GameConfig::TILE_SIZE - (hitbox.getGlobalBounds().top);
				ySpeed = (ySpeed > dist_to_obstacle) ? ySpeed : (dist_to_obstacle + 1);
			}
		}
	}
}

void Player::flipCorrect()
{
	if (xSpeed < 0 && !isFlipped)
	{
		isFlipped = !isFlipped;
		auto rect = currentSprite.getTextureRect();
		rect.left = rect.width;
		rect.width = -rect.width;
		currentSprite.setTextureRect(rect);
		currentSprite.move(-hitbox.offXLeft - 3, 0);
	}
	else if (xSpeed > 0 && isFlipped)
	{
		isFlipped = !isFlipped;
		auto rect = currentSprite.getTextureRect();
		rect.left = 0;
		rect.width = -rect.width;
		currentSprite.setTextureRect(rect);
		currentSprite.move(hitbox.offXLeft + 3, 0);

	}
}

void Player::updateTexture()
{
	if (killed) return;
	if (casting)
	{
		currentSprite.setTexture(am->casting.at(animIndex));
		animIndex++;
		animIndex %= 11;
		if (animIndex == 10)
		{
			casting = !casting;
			animIndex = 0;
		}
	}
	else if (xSpeed != 0 && ySpeed == 0)
	{
		currentSprite.setTexture(am->run.at(animIndex));
		animIndex++;
		animIndex %= 6;
	}
	else if (ySpeed != 0)
	{
		currentSprite.setTexture(am->jumpFall);
	}
	else
	{
		currentSprite.setTexture(am->playerIdle);
	}
	currentSprite.setScale(0.2, 0.2);
}

void Player::checkDamage(Screen_1& screen)
{
	for (auto& e : screen.enemies)
	{
		if (e->killed) continue;
		if (e->hitbox.getGlobalBounds().intersects(hitbox.getGlobalBounds()))
		{
			am->soundDeath.play();
			if (screen.statusBar.lives == 0) am->soundGameover.play();
			killed = true;
			animIndex = 0;
			return;
		}
	}
}

void Player::checkCoin(Screen_1& screen)
{

	for (auto c = begin(screen.coins); c != end(screen.coins);)
	{
		if (c->currentSprite.getGlobalBounds().intersects(hitbox.getGlobalBounds()))
		{
			am->soundCoin.play();
			screen.foundCoins.push_back(c->getType());
			c = screen.coins.erase(c);
			screen.statusBar.points += screen.statusBar.COIN_POINT;
		}
		else c++;
	}
}

void Player::animDeath()
{

	if (animCount != 0)
	{
		animCount++;
		if (animCount >= 2)
			animCount = 0;
	}
	else
	{
		currentSprite.setTexture(am->playerDie.at(animIndex));

		animCount++;
		if(animIndex < am->playerDie.size()-1) animIndex++;
	}
	sf::Vector2i size(am->playerDie[0].getSize().x, am->playerDie[0].getSize().y);
	if(!isFlipped) currentSprite.setTextureRect(sf::IntRect(0, 0, size.x, size.y));
	else currentSprite.setTextureRect(sf::IntRect(size.x, 0, -size.x, size.y));
}

void Player::checkTeleport(Screen_1& screen)
{
	if (hitbox.getGlobalBounds().intersects(screen.teleport.currentSprite.getGlobalBounds())
		&& screen.coins.empty())
	{
		am->soundTele.play();
		screen.levelCleared = true;
	}
}

void Player::updateCurrentTiles(Screen_1& screen)
{
	currentTileXLeft = (((hitbox.getGlobalBounds().left) - screen.map.getPosition().x) / GameConfig::TILE_SIZE);
	currentTileXRight = (((hitbox.getGlobalBounds().left + hitbox.getGlobalBounds().width) - screen.map.getPosition().x) / GameConfig::TILE_SIZE);
	currentTileYTop = (((hitbox.getGlobalBounds().top) - screen.map.getPosition().y) / GameConfig::TILE_SIZE);
	currentTileYBottom = (((hitbox.getGlobalBounds().top + hitbox.getGlobalBounds().height) - screen.map.getPosition().y) / GameConfig::TILE_SIZE);
}