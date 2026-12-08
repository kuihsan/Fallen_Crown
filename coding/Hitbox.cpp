#include "Hitbox.h"
#include "GameConfig.h"

Hitbox::Hitbox(){}

Hitbox::Hitbox(int width, int height, int offsetXLeft, int offsetXRight): Hitbox(width, height, offsetXLeft, offsetXRight, 0, 0)
{
}

Hitbox::Hitbox(int width, int height, int offsetXLeft, int offsetXRight, int offsetYTop, int offsetYBottom):
	offXLeft(offsetXLeft), offXRight(offsetXRight), offYTop(offsetYTop), offYBottom(offsetYBottom)
{

	setSize(sf::Vector2f(width - offXLeft - offXRight, height));
}

Hitbox::~Hitbox()
{
}

void Hitbox::updatePosition(sf::FloatRect spriteRect, bool isFlipped)
{
	sf::Vector2f pos(spriteRect.left, spriteRect.top);
	if (isFlipped)
	{
		pos.x += offXRight;
	}
	else
	{
		pos.x += offXLeft;
	}
	setPosition(pos);
}
