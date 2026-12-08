#include "AssetManager.h"
#include "GameConfig.h"

AssetManager::AssetManager()
{

	tiles.loadFromFile("Image/Tiles_64x64.png");
	for (int i = 0; i < GameConfig::NUMBER_OF_MAPS; i++)
	{
		sf::Image map;
		map.loadFromFile("Image/Level/" + std::to_string(i) + ".png");
		maps.push_back(map);
	}
	mapX = maps[1].getSize().x;
	mapY = maps[1].getSize().y;

	backTex.loadFromFile("Image/background1.jpg");
	backSprite.setTexture(backTex);
	backSprite.setScale(1,1);
	mapBack.loadFromFile("Image/Level/map_back.png");

	view = new sf::View(sf::FloatRect(0, 0, GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT));
	menuView = new sf::View(sf::FloatRect(0, 0, GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT));
	statView = new sf::View(sf::FloatRect(0, 0, GameConfig::SCREEN_WIDTH, GameConfig::STATUS_BAR_HEIGHT));
	statView->setViewport(sf::FloatRect(0, 0, 1, 0.1));
	view->setCenter((maps[0].getSize().x*GameConfig::TILE_SIZE) / 2, GameConfig::SCREEN_HEIGHT / 2);

	playerIdle.loadFromFile("Image/Ali/Idle/adventurer-idle-00.png");
	jumpFall.loadFromFile("Image/Ali/Jump/adventurer-fall-00.png");

	for (int i = 0; i <= 5; i++)
	{
		sf::Texture rn;
		rn.loadFromFile("Image/Ali/Run/adventurer-run-0" + std::to_string(i) + ".png");
		run.push_back(rn);
	}

	for (int i = 0; i <= 9; i++)
	{
		sf::Texture die;
		die.loadFromFile("Image/Ali/Die/adventurer-die-0" + std::to_string(i) + ".png");
		playerDie.push_back(die);
	}

	for (int i = 0; i <= 11; i++)
	{
		sf::Texture cast;

		if (i < 10)
		cast.loadFromFile("Image/Ali/Cast/adventurer-cast-0" + std::to_string(i) + ".png");
		else
		cast.loadFromFile("Image/Ali/Cast/adventurer-cast-" + std::to_string(i) + ".png");
		casting.push_back(cast);
	}

	for (int i = 1; i <= 8; i++)
	{
		sf::Texture en1Id;
		en1Id.loadFromFile("Image/Mushroom/Move/row-1-column-" + std::to_string(i) + ".png");
		enemy1Idle.push_back(en1Id);
	}

	enemy1Hit.loadFromFile("Image/Mushroom/Die/row-1-column-2.png");

	for (int i = 1; i <= 8; i++)
	{
		sf::Texture en2Id;
		en2Id.loadFromFile("Image/Bat/row-1-column-" + std::to_string(i) + ".png");
		enemy2.push_back(en2Id);
	}

	for (int i = 0; i < 6; i++)
	{
		sf::Texture t;
		t.loadFromFile("Image/Coin/" + std::to_string(i) + ".png");
		coins.push_back(t);
	}

	for (int i = 1; i < 16; i++)
	{
		sf::Texture t;
		if (i < 10)
			t.loadFromFile("Image/Teleport/1/sprite_0" + std::to_string(i) + ".png");
		else
			t.loadFromFile("Image/Teleport/1/sprite_" + std::to_string(i) + ".png");

		teleport.push_back(t);
	}

	font1.loadFromFile("fonts/Melted Monster.ttf");

	buffGameover.loadFromFile("sound/game_over.wav");
	soundGameover.setBuffer(buffGameover);

	buffDeath.loadFromFile("sound/death.wav");
	soundDeath.setBuffer(buffDeath);

	buffFall.loadFromFile("sound/fall.wav");
	soundFall.setBuffer(buffFall);

	buffTele.loadFromFile("sound/Teleport.wav");
	soundTele.setBuffer(buffTele);

	buffSpell.loadFromFile("sound/Spell casted.wav");
	soundSpell.setBuffer(buffSpell);
	soundSpell.setVolume(45);

	buffMonster.loadFromFile("sound/monster_death.wav");
	soundMonster.setBuffer(buffMonster);
	soundMonster.setVolume(45);

	buffCoin.loadFromFile("sound/coin.wav");
	soundCoin.setBuffer(buffCoin);

	buffJump.loadFromFile("sound/jump.wav");
	soundJump.setBuffer(buffJump);
	soundJump.setVolume(45);

	music1.openFromFile("sound/DARKNESS.ogg");
	music1.setVolume(45);
}

AssetManager::~AssetManager()
{
}
