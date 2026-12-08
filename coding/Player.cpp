#include "Player.h"
#include "Screen_1.h"

Player::Player(AssetManager* _am): am(_am)

{

	current_sprite.setTexture(am->player_idle);

	current_sprite.setScale(0.2, 0.2);

	current_sprite.setPosition(0, 50);

	hitbox = Hitbox(current_sprite.getGlobalBounds().width, current_sprite.getGlobalBounds().height, 15, 36);

	hitbox.update_position(current_sprite.getGlobalBounds(), is_flipped);
}

Player::Player(const Player& p): Player(p.am){}

Player::~Player()
{
}

void Player::update(Screen_1& screen)
{

	y_speed += (g*am->seconds_pr_frame);

	flip_correct();
	update_current_tiles(screen);
	check_map_collision_x(screen);
	move_x(screen);
	hitbox.update_position(current_sprite.getGlobalBounds(), is_flipped);
	update_current_tiles(screen);
	check_map_collision_y(screen);
	move_y(screen);
	hitbox.update_position(current_sprite.getGlobalBounds(), is_flipped);

	if (!killed && !screen.exit && !screen.level_cleared)
	{

		update_tex();
		check_out_of_bounds(screen);
		check_damage(screen);
		check_coin(screen);
		check_teleport(screen);
	}

	if(killed) anim_death();

}

void Player::check_out_of_bounds(Screen_1& screen)
{
	auto rect = current_sprite.getGlobalBounds();
	if (rect.top > 20 * 64 || screen.status_bar.time == 0)
	{
		am->soundfall.play();
		if (screen.status_bar.lives == 0) am->soundgameover.play();
		killed = true;
		return;
	}
}

void Player::move_x(Screen_1& screen)
{

	if (((x_speed > 0 && hitbox.getGlobalBounds().left > am->view->getCenter().x)
		|| (x_speed < 0 && hitbox.getGlobalBounds().left < am->view->getCenter().x )))
	{
		am->view->move(x_speed, 0);
		screen.back_map.move(x_speed*(0.7), 0);
	}

	current_sprite.move(x_speed, 0);
}

void Player::move_y(Screen_1& screen)
{
	current_sprite.move(0, y_speed);
}

void Player::check_map_collision_x(Screen_1& screen)
{

	if (x_speed > 0)
	{
		for (int i = current_tile_y_top; i <= current_tile_y_bottom; i++)
		{
			if (!screen.check_map_void(current_tile_x_right + 1, i))
			{
			double dist_to_obstacle = screen.get_cord_of_tile(current_tile_x_right + 1, i).x -
			(hitbox.getGlobalBounds().left + hitbox.getGlobalBounds().width);
			x_speed = (x_speed <= dist_to_obstacle) ? x_speed : (dist_to_obstacle - 1);
			}
		}
	}

	else if (x_speed < 0)
	{
		for (int i = current_tile_y_top; i <= current_tile_y_bottom; i++)
		{
			if (!screen.check_map_void(current_tile_x_left - 1, i))
			{
				double dist_to_obstacle = screen.get_cord_of_tile(current_tile_x_left + -1, i).x + am->tile_size - hitbox.getGlobalBounds().left;
				x_speed = (x_speed > dist_to_obstacle) ? x_speed : (dist_to_obstacle + 1);
			}
		}
	}
}

void Player::check_map_collision_y(Screen_1& screen)
{

	if (y_speed > 0)
	{
		for (int i = current_tile_x_left; i <= current_tile_x_right; i++)
		{
			if (!screen.check_map_void(i, current_tile_y_bottom + 1))
			{
				double dist_to_obstacle = screen.get_cord_of_tile(i, current_tile_y_bottom + 1).y -
				(hitbox.getGlobalBounds().top + hitbox.getGlobalBounds().height);
				y_speed = (y_speed < dist_to_obstacle) ? y_speed : (dist_to_obstacle - 1);
				if (dist_to_obstacle < 2) y_speed = 0;
			}
		}
	}

	else if (y_speed < 0)
	{
		for (int i = current_tile_x_left; i <= current_tile_x_right; i++)
		{
			if (!screen.check_map_void(i, current_tile_y_top - 1))
			{
				double dist_to_obstacle = screen.get_cord_of_tile(i, current_tile_y_top - 1).y +
				am->tile_size - (hitbox.getGlobalBounds().top);
				y_speed = (y_speed > dist_to_obstacle) ? y_speed : (dist_to_obstacle + 1);
			}
		}
	}
}

void Player::flip_correct()
{
	if (x_speed < 0 && !is_flipped)
	{
		is_flipped = !is_flipped;
		auto rect = current_sprite.getTextureRect();
		rect.left = rect.width;
		rect.width = -rect.width;
		current_sprite.setTextureRect(rect);
		current_sprite.move(-hitbox.off_x_l - 3, 0);
	}
	else if (x_speed > 0 && is_flipped)
	{
		is_flipped = !is_flipped;
		auto rect = current_sprite.getTextureRect();
		rect.left = 0;
		rect.width = -rect.width;
		current_sprite.setTextureRect(rect);
		current_sprite.move(hitbox.off_x_l + 3, 0);

	}
}

void Player::update_tex()
{
	if (killed) return;
	if (casting)
	{
		current_sprite.setTexture(am->casting.at(anim_index));
		anim_index++;
		anim_index %= 11;
		if (anim_index == 10)
		{
			casting = !casting;
			anim_index = 0;
		}
	}
	else if (x_speed != 0 && y_speed == 0)
	{
		current_sprite.setTexture(am->run.at(anim_index));
		anim_index++;
		anim_index %= 6;
	}
	else if (y_speed != 0)
	{
		current_sprite.setTexture(am->jump_fall);
	}
	else
	{
		current_sprite.setTexture(am->player_idle);
	}
	current_sprite.setScale(0.2, 0.2);
}

void Player::check_damage(Screen_1& screen)
{
	for (auto& e : screen.enemies)
	{
		if (e->killed) continue;
		if (e->hitbox.getGlobalBounds().intersects(hitbox.getGlobalBounds()))
		{
			am->sounddeath.play();
			if (screen.status_bar.lives == 0) am->soundgameover.play();
			killed = true;
			anim_index = 0;
			return;
		}
	}
}

void Player::check_coin(Screen_1& screen)
{

	for (auto c = begin(screen.coins); c != end(screen.coins);)
	{
		if (c->current_sprite.getGlobalBounds().intersects(hitbox.getGlobalBounds()))
		{
			am->soundcoin.play();
			screen.found_coins.push_back(c->get_type());
			c = screen.coins.erase(c);
			screen.status_bar.points += screen.status_bar.coin_point;
		}
		else c++;
	}
}

void Player::anim_death()
{

	if (anim_count != 0)
	{
		anim_count++;
		if (anim_count >= 2)
			anim_count = 0;
	}
	else
	{
		current_sprite.setTexture(am->player_die.at(anim_index));

		anim_count++;
		if(anim_index < am->player_die.size()-1) anim_index++;
	}
	sf::Vector2i size(am->player_die[0].getSize().x, am->player_die[0].getSize().y);
	if(!is_flipped) current_sprite.setTextureRect(sf::IntRect(0, 0, size.x, size.y));
	else current_sprite.setTextureRect(sf::IntRect(size.x, 0, -size.x, size.y));
}

void Player::check_teleport(Screen_1& screen)
{
	if (hitbox.getGlobalBounds().intersects(screen.teleport.current_sprite.getGlobalBounds())
		&& screen.coins.empty())
	{
		am->soundtele.play();
		screen.level_cleared = true;
	}
}

void Player::update_current_tiles(Screen_1& screen)
{
	current_tile_x_left = (((hitbox.getGlobalBounds().left) - screen.map.getPosition().x) / am->tile_size);
	current_tile_x_right = (((hitbox.getGlobalBounds().left + hitbox.getGlobalBounds().width) - screen.map.getPosition().x) / am->tile_size);
	current_tile_y_top = (((hitbox.getGlobalBounds().top) - screen.map.getPosition().y) / am->tile_size);
	current_tile_y_bottom = (((hitbox.getGlobalBounds().top + hitbox.getGlobalBounds().height) - screen.map.getPosition().y) / am->tile_size);
}