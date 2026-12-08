#include "Screen_1.h"

Screen_1::Screen_1(AssetManager* _am) : am(_am), player(_am), status_bar(_am), menu(_am), highscore(_am), teleport(_am)

{
	init_level();
	init_background();
}

void Screen_1::reset()
{
	level_cleared = false;
	game_over_delay = 120;
	status_bar.time = 300;
	player = Player(am);
	player.update(*this);

	Coin c;
	c.reset_statics();
	found_coins.clear();

	init_level();
	init_background();

	if(level == 0)
	am->view->setCenter(am->s_width/2 , am->s_height/2 );

	else am->view->setCenter(player.current_sprite.getGlobalBounds().left, am->s_height / 2);

}

Screen_1::~Screen_1()
{
}

int Screen_1::Run(sf::RenderWindow& window)
{
	bool pause = false;
	while (true)
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
				return 0;
			}
			if (event.type == sf::Event::KeyPressed)
			{
				switch (event.key.code)
				{
				case sf::Keyboard::Escape:
					if(show_menu) show_menu = true;
					else if (show_scores)
					{
						show_scores = false;
						show_menu = true;
					}
					else show_menu = true;
					break;
				case sf::Keyboard::W:
				{
					if (show_menu)
						menu.update('u');
					break;
				}
				case sf::Keyboard::S:
					if (show_menu)
						menu.update('d');
					break;
				case sf::Keyboard::Enter:
					if (show_menu)
						menu.do_action(*this);
					else if (show_scores)
					{
						show_scores = false;
						show_menu = true;
					}
					break;
				case sf::Keyboard::D:
					if (show_menu || show_scores) break;
					move_left = false;
					move_right = true;
					break;
				case sf::Keyboard::A:
					if (show_menu || show_scores) break;
					move_right = false;
					move_left = true;
					break;
				case sf::Keyboard::Space:
					if (show_menu || show_scores) break;
					if (player.y_speed == 0)
					{
						am->soundjump.play();
						player.y_speed = -35;
					}
					break;
				case sf::Keyboard::P:
					if (show_menu || show_scores) break;
					pause = !pause;
					break;
				case sf::Keyboard::J:
					if (show_menu || show_scores) break;
					spell_casted(false, false);
					break;
				}
			}
			if (event.type == sf::Event::KeyReleased)
			{
				switch (event.key.code)
				{
				case sf::Keyboard::D:
					move_right = false;
					break;
				case sf::Keyboard::A:
					move_left = false;
					break;
				}
			}
		}

		if (exit)
		{
			return 0;
		}
		if (player.killed)
		{
			move_left = false;
			move_right = false;

			if (game_over_delay == 0)
			{
				status_bar.lives--;
				Coin c;
				c.reset_statics();
				if (status_bar.lives < 0)
				{
					highscore.save(status_bar.points);
					return 2;
				}
				reset();
			}
			if(game_over_delay > 0) game_over_delay--;

		}
		if (level_cleared)
		{
			move_left = false;
			move_right = false;

			if (game_over_delay == 0 && status_bar.time == 0)
			{
				if(level < no_of_levels) level++;
				else
				{
					Coin c;
					c.reset_statics();
					end_master = std::chrono::high_resolution_clock::now();
					auto seconds = std::chrono::duration_cast<std::chrono::seconds>(end_master - master_clock);
					highscore.save(status_bar.points);
					return 2;
				}
				reset();
			}
			if(game_over_delay > 0) game_over_delay--;

		}
		if (move_left)
		{
			player.x_speed = -15;
		}
		else if (move_right)
		{
			player.x_speed = 15;
		}
		else player.x_speed = 0;

		t1 = std::chrono::high_resolution_clock::now();
		auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t2);
		if (milliseconds.count() > millis_pr_frame)
		{
			if (!pause)
			{

				if(!show_menu && !show_scores) player.update(*this);
				for (auto& i : enemies) i->update(*this);
				for (auto& i : spells) i.update();
				for (auto& i : coins) i.update();
				teleport.update();
				am->back_sprite.setPosition(am->view->getCenter().x - am->view->getSize().y, 0);
				check_spell_out_of_view(window);
				check_spell_hit_enemy();
				delete_enemies();
				status_bar.update(*this);
				if (draw_header_count > 0) draw_header_count--;
			}
			t2 = std::chrono::high_resolution_clock::now();

		}

		window.clear();
		window.setView(*am->view);
		window.draw(am->back_sprite);
		window.draw(back_map);
		window.draw(map);
		for (auto i : coins) window.draw(i.current_sprite);
		window.draw(teleport.current_sprite);
		if(!show_menu && !show_scores) window.draw(player.current_sprite);
		for (const auto& i : enemies)
		{
			window.draw(i->current_sprite);
		}
		for (auto i : spells) window.draw(i);

		if (draw_header_count != 0) window.draw(headline);

		if (show_menu)
		{
			window.setView(*am->menu_view);
			menu.draw(window);
		}
		else if (show_scores)
		{
			window.setView(*am->menu_view);
			highscore.draw(window);
		}
		else
		{
			window.setView(*am->stat_view);
			status_bar.draw(window);
		}

		window.display();
	}
}

void Screen_1::init_background()
{
	int id = -1;
	current_background.clear();

	for (int i = 0; i < am->map_back.getSize().y; i++)
	{
		for (int j = 0; j < am->map_back.getSize().x; j++)
		{
			current_background.push_back(id);
		}
	}

	back_map.load("Image/Tiles_64x64.png",
				sf::Vector2u(am->tile_size, am->tile_size),
				current_background,
				am->map_back.getSize().x,
				am->map_back.getSize().y);
}

void Screen_1::init_level()
{

	int id = 0;
	current_level.clear();
	coins.clear();
	enemies.clear();

	std::cout << "Start" << std::endl;

	for (int i = 0; i < am->maps[level].getSize().y; i++)
	{
		for (int j = 0; j < am->maps[level].getSize().x; j++)
		{
			sf::Color c = am->maps[level].getPixel(j, i);

			if (c == sf::Color(0x4CFF00FF))
			{
				id = 12;
			}
			else if (c == sf::Color(0x7F6A00FF))
			{
				id = -1;
				enemies.emplace_back(std::make_unique<Mushroom>(am, get_cord_of_tile(j, i)));
			}
			else if (c == sf::Color(0x0094FFFF))
			{
				id = -1;
				enemies.emplace_back(std::make_unique<Bat>(am, get_cord_of_tile(j, i), sf::Vector2i(j, i)));
			}
			else if (c == sf::Color(0x00FFFFFF))
			{
				id = -1;
				Coin c(am, get_cord_of_tile(j, i));
				coins.push_back(c);
			}
			else if (c == sf::Color(0xFF6A00FF))
			{
				id = -1;
				teleport.set_pos(get_cord_of_tile(j, i));
			}
			else { id = -1; }

			current_level.push_back(id);
		}
	}

	map.load("Image/Tiles_64x64.png",
			sf::Vector2u(am->tile_size, am->tile_size),
			current_level,
			am->maps[level].getSize().x,
			am->maps[level].getSize().y);
}

bool Screen_1::check_map_void(int x, int y)
{
	if (x < 0 || x >= map.m_width || y < 0 || y >= map.m_height)
	return true;
	return (current_level.at(y*map.m_width + x) == -1);
}

sf::Vector2f Screen_1::get_cord_of_tile(int x, int y)
{
	return sf::Vector2f((x * am->tile_size) + map.getPosition().x,

						 y*am->tile_size + map.getPosition().y);

}

void Screen_1::spell_casted(bool up, bool down)
{
	am->soundspell.play();
	player.casting = true;
	player.anim_index = 0;
	auto playerRect = player.current_sprite.getGlobalBounds();
	Spell b(player.current_sprite.getGlobalBounds(), !player.is_flipped, up, down);

	spells.push_back(b);

}

void Screen_1::check_spell_hit_enemy()
{
	for (auto s = begin(spells); s != end(spells);)
	{
		for (auto e = begin(enemies); e != end(enemies);)
		{
			if (s->getGlobalBounds().intersects((*e)->hitbox.getGlobalBounds()) && !(*e)->killed)
			{
				am->soundmonster.play();
				(*e)->y_speed = - 15;

				if ((s->speed.x < 0 && (*e)->x_speed > 0) || s->speed.x > 0 && (*e)->x_speed < 0)
				(*e)->x_speed *= -1;
				(*e)->killed = true;

				s = spells.erase(s);
				status_bar.points += status_bar.monster_point;
				if (s == end(spells)) return;
			}
			e++;
		}
		s++;
	}
}

void Screen_1::delete_enemies()
{
	for (auto e = enemies.begin(); e != enemies.end();)
	{
		if ((*e)->y_speed == 0 && (*e)->killed) e = enemies.erase(e);
		else e++;
	}
}

void Screen_1::check_spell_out_of_view(sf::RenderWindow& window)
{

	for (auto s = begin(spells); s != end(spells);)
	{
		auto s_pos = window.mapCoordsToPixel(s->getPosition(), *am->view);
		if (s_pos.x < 0 || s_pos.x > am->s_width)
		{
			s = spells.erase(s);
		}
		else
		{
			s++;
		}
	}

}