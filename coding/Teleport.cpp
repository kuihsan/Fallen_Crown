#include "Teleport.h"
#include "GameConfig.h"

Teleport::Teleport(){}

Teleport::Teleport(AssetManager* assetManager): am(assetManager)
{
	currentSprite.setTexture(am->teleport.at(animIndex));
	currentSprite.setOrigin(am->teleport.at(0).getSize().x / 1.5, (am->teleport.at(0).getSize().y) / 1.5);
	currentSprite.setPosition(50, 600);
}

Teleport::~Teleport()
{
}

void Teleport::setPosition(sf::Vector2f pos)
{
	currentSprite.setPosition(pos.x + 32, pos.y + 32);
}

void Teleport::update()
{
	updateTexture();
}

void Teleport::updateTexture()
{
	currentSprite.setTexture(am->teleport.at(animIndex));
	animIndex++;
	if (animIndex >= 15) animIndex = 0;
}
