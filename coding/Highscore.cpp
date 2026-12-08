#include "Highscore.h"
#include "GameConfig.h"
#include "Screen_1.h"

Highscore::Highscore(AssetManager* assetManager) : am(assetManager)
{

	load();

	setSize(sf::Vector2f(GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT));

	setFillColor(sf::Color(0x00000088));

	rect = getGlobalBounds();

	sf::Vector2f pos(rect.left + rect.width / 2, 300);

	for (int i = 0; i < 4; i++)
	{

		sf::Text t;

		t.setFont(am->font1);

		t.setCharacterSize((i == 0) ? 80 : 50);

		t.setOutlineThickness(5);

		t.setFillColor(sf::Color(255, 255, 255, 255));

		t.setOutlineColor(sf::Color(0x000000FF));

		t.setStyle(sf::Text::Bold);

		auto rect = t.getGlobalBounds();

		t.setOrigin(rect.width / 2, rect.height / 2);

		t.setPosition(pos);

		texts.push_back(t);

		pos.y += (i == 0) ? 200 : 100;
	}

	texts[0].setString("Highscores");

	texts[1].setString("Player: " + std::to_string(highscore));

	texts[3].setString("Back");
	texts[3].setFillColor(sf::Color(0xff0000FF));
}

Highscore::~Highscore()
{
}

void Highscore::load()
{

	std::ifstream ist("highscore.txt");

	ist >> highscore;

	ist.close();

}

void Highscore::save(int score)
{

	std::ofstream ost("highscore.txt");

	ost << ((highscore < score) ? score : highscore);

	ost.close();

	load();
}

void Highscore::draw(sf::RenderWindow& window)
{

	texts[0].setString("Highscores");
	texts[1].setString("Player: " + std::to_string(highscore));

	window.draw(*this);
	sf::Vector2f pos(rect.left + rect.width / 2, 300);
	for (auto t = texts.begin(); t != texts.end();)
	{
		auto rect = t->getGlobalBounds();
		t->setOrigin(rect.width / 2, rect.height / 2);
		t->setPosition(pos);
		window.draw(*t);
		pos.y += (t == texts.begin()) ? 200 : 100;
		t++;
	}
}
