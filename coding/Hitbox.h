#pragma once
#include <SFML/Graphics.hpp>

class Hitbox : public sf::RectangleShape
{
public:
	Hitbox();
	Hitbox(int width, int height, int offsetXLeft, int offsetXRight);
	Hitbox(int width, int height, int offsetXLeft, int offsetXRight, int offsetYTop, int offsetYBottom);
	~Hitbox();
	
	void updatePosition(sf::FloatRect spriteRect, bool isFlipped);

	int offXLeft{};
	int offXRight{};
	int offYTop{};
	int offYBottom{};
};

