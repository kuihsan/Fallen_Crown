#include "Bat.h"
#include "Screen_1.h"
#include"Mushroom.h"

Bat::Bat(AssetManager* _am, sf::Vector2f pos, sf::Vector2i _init_pos): Enemy(_am, pos), init_pos(_init_pos)
{

	current_sprite.setTexture(am->enemy2[0]);

	x_speed = bspeed;
	y_speed = 0.5;
	hitbox = Hitbox(current_sprite.getGlobalBounds().width, current_sprite.getGlobalBounds().height, 14, 5, 11, 9);

	hitbox.update_position(current_sprite.getGlobalBounds(), is_flipped);
}

Bat::~Bat()
{
}

void Bat::update(Screen_1& screen)
{

	if(killed) y_speed += (g*am->seconds_pr_frame);

	if (!killed) flip_correct();

	update_current_tiles(screen);
	if (!killed) check_map_collision_x(screen);
	move_x(screen);
	hitbox.update_position(current_sprite.getGlobalBounds(), is_flipped);
	update_current_tiles(screen);
	if(!killed)check_map_collision_y(screen);
	move_y(screen);
	hitbox.update_position(current_sprite.getGlobalBounds(), is_flipped);

	update_tex();
}

void Bat::update_tex()
{
	if (killed) current_sprite.setRotation(180);
	else
	{
		anim_counter++;
		if (anim_counter > max_anim_delay)
		{

			current_sprite.setTexture(am->enemy2[anim_index]);
			anim_index++;
			anim_index %= 8;

			anim_counter = 0;
		}
	}
}

void Bat::flip_correct()
{
	if (x_speed < 0 && is_flipped)
	{

		is_flipped = !is_flipped;
		auto rect = current_sprite.getTextureRect();
		rect.left = rect.width;
		rect.width = -rect.width;
		current_sprite.setTextureRect(rect);
	}
	else if (x_speed > 0 && !is_flipped)
	{

		is_flipped = !is_flipped;
		auto rect = current_sprite.getTextureRect();
		rect.left = 0;
		rect.width = -rect.width;
		current_sprite.setTextureRect(rect);
	}
}

void Bat::check_map_collision_x(Screen_1& screen)
{

	if (x_speed > 0)
	{
		if (!screen.check_map_void(current_tile_x_right, current_tile_y_bottom) ||
			current_tile_x_right - init_pos.x >= limits.x)
		{
			x_speed *= -1;
		}
	}

	else if (x_speed < 0)
	{
		if (!screen.check_map_void(current_tile_x_left, current_tile_y_bottom) ||
			abs(current_tile_x_left - init_pos.x) >= limits.x)
		{
			x_speed *= -1;
		}
	}
}

void Bat::check_map_collision_y(Screen_1& screen)
{

	if (y_speed > 0)
	{

		if (!screen.check_map_void(current_tile_x_right, current_tile_y_bottom) ||
			abs(current_tile_y_bottom - init_pos.y) >= limits.y)
		{
			y_speed *= -1;
		}
	}

	else if (y_speed < 0)
	{
		if (!screen.check_map_void(current_tile_x_left, current_tile_y_top) ||
			abs(current_tile_y_top - init_pos.y) >= limits.y)
		{

			y_speed *= -1;
		}
	}
}
