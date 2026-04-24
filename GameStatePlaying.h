#pragma once
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include "Platform.h"
#include "Ball.h"
#include "Block.h"
#include "DurableBlock.h"
#include "GlassBlock.h"
#include "GameStateData.h"

namespace ArkanoidGame
{
	class Game;

	class GameStatePlayingData: public GameStateData
	{
	public:
		void Init() override;
		void HandleWindowEvent(const sf::Event& event) override;
		void Update(float timeDelta) override;
		void Draw(sf::RenderWindow& window) override;

		void CreatBlocks();

	private:
		sf::Font font;
		sf::Texture platformTex;
		sf::Texture ballTex;
		sf::Texture blockTex;
		sf::SoundBuffer eatAppleSoundBuffer;
		sf::SoundBuffer gameOverSoundBuffer;
		sf::SoundBuffer gameWinSoundBuffer;

		std::vector<std::shared_ptr<GameObject>> gameObjects;
		//std::vector<Block> blocks;

		sf::RectangleShape background;

		// Sounds
		sf::Sound eatAppleSound;
		sf::Sound gameOverSound;
		sf::Sound gameWinSound;

		bool isGameStart = false;
	};
	
}
