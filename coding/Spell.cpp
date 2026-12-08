#include "Spell.h"
#include "GameConfig.h"

Spell::Spell(sf::FloatRect player_rect, bool left_dir, bool up, bool down)
{
	setRadius(5);
	setFillColor(sf::Color::Color::White);
	setOutlineThickness(4);
	setOutlineColor(sf::Color::Color::Blue);

	if (left_dir)
	{
		speed.x = 20;
		setPosition(player_rect.left + 80, player_rect.top + 35);

	}
	else
	{
		speed.x = -20;
		setPosition(player_rect.left, player_rect.top + 35);
	}

	if (up) speed.y = -2;
	else if (down) speed.y = 2;
	else speed.y = 0;
}

Spell::~Spell()
{
}

void Spell::update()
{
	move(speed.x, speed.y);
}
