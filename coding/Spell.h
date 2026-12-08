#pragma once
#include <SFML/Graphics.hpp>

class Spell : public sf::CircleShape
{
public:
	Spell(sf::FloatRect playerRect, bool leftDir, bool up, bool down);
	~Spell();

	sf::Vector2f speed;
	void update();
};

