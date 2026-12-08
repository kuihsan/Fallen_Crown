#include <SFML/Graphics.hpp>

#include <SFML/Window.hpp>
#include "Screen_1.h"

#include "AssetManager.h"

int main()
{
	srand(time(0));

	AssetManager am;
	am.music1.play();
	am.music1.setLoop(true);
	sf::RenderWindow window(sf::VideoMode(1920, 1080), "Fallen Crown.exe", sf::Style::Resize);

	window.setFramerateLimit(60);
	window.setKeyRepeatEnabled(false);
	std::vector<cScreen*> Screens;
	int screen = 0;
	cScreen* s0 = new Screen_1(&am);
	Screens.push_back(s0);
	while (screen <= 0)
	{
		screen = Screens[screen]->Run(window);
		if (screen == 0) break;
		if (screen == 2)
		{
			delete Screens[0];
			cScreen* s0 = new Screen_1(&am);
			Screens.push_back(s0);
			screen = 0;
		}
	}
	return 0;
}

