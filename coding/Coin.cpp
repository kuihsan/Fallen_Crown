#include "Coin.h"

int Coin::count = 0;

Coin::Coin(){}

Coin::Coin(AssetManager* _am, sf::Vector2f pos): am(_am)
{

	current_sprite.setTexture(am->coins.at(count));

	current_sprite.setTextureRect(sf::IntRect(0, 0, am->coins.at(0).getSize().x / no_of_tiles, am->coins.at(0).getSize().y));

	current_sprite.setOrigin((am->coins.at(0).getSize().x / no_of_tiles) / 2, (am->coins.at(0).getSize().y) / 2);

	current_sprite.setPosition(pos.x+32, pos.y+32);

	type = count;

	count++;
}

Coin::~Coin()
{
}

void Coin::update()
{
	update_tex();
}

void Coin::update_tex()
{

	if (current_anim_delay >= anim_delay)
	{

		current_sprite.setTextureRect
		(sf::IntRect(current_anim_index *(am->coins.at(0).getSize().x / no_of_tiles),
			0,
			am->coins.at(0).getSize().x / no_of_tiles,
			am->coins.at(0).getSize().y));

		current_anim_index++;

		if (current_anim_index >= no_of_tiles) current_anim_index = 0;
		current_anim_delay = 0;
	}
	else current_anim_delay++;
}

void Coin::reset_statics()
{
	count = 0;
}
