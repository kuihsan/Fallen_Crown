#include "Menu.h"
#include "Screen_1.h"
#include "GameConfig.h"

Menu::Menu(AssetManager* assetManager): am(assetManager)
{
	setSize(sf::Vector2f(GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT));
	setFillColor(sf::Color(0x00000088));
	menuRect = getGlobalBounds();

	sf::Vector2f pos(menuRect.left + menuRect.width / 2, 300);

	for (int i = 0; i < strings.size(); i++)
	{
		sf::Text t;
		t.setFont(am->font1);
		t.setCharacterSize((i == 0) ? 80 : 50);
		t.setOutlineThickness(5);

		t.setFillColor((i == choice) ? sf::Color(0xff0000FF) : sf::Color(255, 255, 255, 255));
		t.setOutlineColor(sf::Color(0x000000FF));
		t.setString(strings[i]);
		t.setStyle(sf::Text::Bold);
		auto rect = t.getGlobalBounds();
		t.setOrigin(rect.width / 2, rect.height / 2);
		t.setPosition(pos);
		texts.push_back(t);
		pos.y += (i == 0) ? 200 : 100;
	}
}

Menu::~Menu()
{
}

void Menu::draw(sf::RenderWindow& window)
{
	window.draw(*this);
	for (auto i : texts) window.draw(i);
}

void Menu::update(char c)
{
	switch (c)
	{
	case 'u':
		if (choice > minChoice) choice--;
		break;
	case 'd':
		if (choice < maxChoice) choice++;
		break;
	}

	for (int i = 0; i < texts.size(); i++)
	{
		texts[i].setFillColor((i == choice) ? sf::Color(0xff0000FF) : sf::Color(255, 255, 255, 255));
	}
}

void Menu::doAction(Screen_1& screen)
{
	switch (choice)
	{

	case 2:
		screen.showMenu = false;
		screen.currentLevel = 0;
		screen.reset();
		screen.masterClock = std::chrono::high_resolution_clock::now();
		break;

	case 3:
		screen.showMenu = false;
		screen.showScores = true;
		break;

	case 4:
		screen.exitGame = true;
		break;
	}
}