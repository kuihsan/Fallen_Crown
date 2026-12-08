#include "Status_bar.h"
#include "GameConfig.h"
#include "Screen_1.h"

Status_bar::Status_bar(AssetManager* assetManager): am(assetManager)
{

	setSize(sf::Vector2f(GameConfig::SCREEN_WIDTH, GameConfig::STATUS_BAR_HEIGHT));
	setFillColor(sf::Color(0x00000055));
	barRect = getGlobalBounds();

	figure.setTexture(am->playerIdle);
	figure.setScale(0.2, 0.2);
	auto figure_rect = figure.getGlobalBounds();

	figure.setPosition(10, 10);

	lifeText.setFont(am->font1);
	lifeText.setCharacterSize(CHARACTER_SIZE);
	lifeText.setString("X " + std::to_string(lives));
	sf::FloatRect life_rect = lifeText.getGlobalBounds();
	lifeText.setOrigin(life_rect.width / 2, life_rect.height / 2);
	lifeText.setPosition(120, barRect.top + barRect.height / 2);

	timeText.setFont(am->font1);
	timeText.setCharacterSize(CHARACTER_SIZE);
	timeText.setString("Time: " + std::to_string(time));
	sf::FloatRect time_rect = timeText.getGlobalBounds();
	timeText.setOrigin(time_rect.width / 2, time_rect.height / 2);
	timeText.setPosition(barRect.left + barRect.width /4, barRect.top + barRect.height/2.5);

	pointText.setFont(am->font1);
	pointText.setCharacterSize(CHARACTER_SIZE);
	pointText.setString("Points: " + std::to_string(points));
	sf::FloatRect point_rect = pointText.getGlobalBounds();
	pointText.setOrigin(point_rect.width / 2, point_rect.height / 2);
	pointText.setPosition(barRect.left + barRect.width / 4, barRect.top + barRect.height /1.5);

	sf::Vector2f pos(680, barRect.height / 2);
	for (int i = 0; i < am->coins.size(); i++)
	{
		sf::Sprite s;
		s.setTexture(am->coins.at(i));
		s.setTextureRect(sf::IntRect(0, 0, am->coins.at(i).getSize().x / 5, am->coins.at(i).getSize().y));
		s.setOrigin((am->coins.at(0).getSize().x / 8) / 2, (am->coins.at(0).getSize().y) / 2);
		s.setPosition(pos);
		s.setColor(sf::Color(0xFFFFFF22));
		coins.push_back(s);

		pos.x += 40;
	}
}

Status_bar::~Status_bar()
{
}

void Status_bar::update(Screen_1& screen)
{
	if (screen.levelCleared)
	{
		points += TIME_POINT;
		time--;
		timeText.setString("Time: " + std::to_string(time));
	}
	lifeText.setString("X " + std::to_string(lives));
	pointText.setString("Points: " + std::to_string(points));
	frameCount++;
	if (frameCount >= 30)
	{
		timeText.setString("Time: " + std::to_string(time));
		time--;
		frameCount = 0;
	}

	for (int i = 0; i < screen.foundCoins.size(); i++)
	{
		coins[screen.foundCoins[i]].setColor(sf::Color(0xFFFFFFFF));
	}
	if (screen.foundCoins.empty())
	{
		for (auto& i : coins) i.setColor(sf::Color(0xFFFFFF22));
	}

}

void Status_bar::draw(sf::RenderWindow& window)
{
	window.draw(*this);
	window.draw(figure);
	window.draw(lifeText);
	window.draw(timeText);
	window.draw(pointText);
	for (auto& i : coins) window.draw(i);
}
