#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <memory>
#include <vector>
#include "Screen_1.h"
#include "AssetManager.h"
#include "GameConfig.h"

int main()
{
	srand(static_cast<unsigned>(time(0)));

	AssetManager am;
	am.music1.play();
	am.music1.setLoop(true);
	
	sf::RenderWindow window(
		sf::VideoMode(GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT),
		GameConfig::WINDOW_TITLE,
		sf::Style::Resize
	);

	window.setFramerateLimit(GameConfig::FRAME_RATE);
	window.setKeyRepeatEnabled(false);
	
	std::vector<std::unique_ptr<cScreen>> screens;
	int screenId = 0;
	
	screens.push_back(std::make_unique<Screen_1>(&am));
	
	while (screenId <= 0)
	{
		screenId = screens[screenId]->Run(window);
		
		if (screenId == 0) break;
		
		if (screenId == 2)
		{
			screens.clear();
			screens.push_back(std::make_unique<Screen_1>(&am));
			screenId = 0;
		}
	}
	
	return 0;
}

