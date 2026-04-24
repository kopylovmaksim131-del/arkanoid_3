#include "GameStatePlaying.h"
#include "Application.h"
#include "Game.h"
#include "Text.h"
#include <assert.h>
#include <sstream>
#include <random>
#include <chrono>
#include <algorithm> 

namespace ArkanoidGame
{
	void GameStatePlayingData::Init()
	{	
		assert(font.loadFromFile(FONTS_PATH + "Roboto-Regular.ttf"));
		assert(eatAppleSoundBuffer.loadFromFile(SOUNDS_PATH + "AppleEat.wav"));
		assert(gameOverSoundBuffer.loadFromFile(SOUNDS_PATH + "Death.wav"));
		assert(gameWinSoundBuffer.loadFromFile(SOUNDS_PATH + "WinSound.wav"));
		Platform::LoadTexture();
		Ball::LoadTexture();
		Block::LoadTexture();

		gameObjects.emplace_back(std::make_shared<Platform>());
		gameObjects.emplace_back(std::make_shared<Ball>());

		for (auto&& object : gameObjects)
		{
			object->Init();
		}

		CreatBlocks();

		background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEGHT));
		background.setPosition(0.f, 0.f);
		background.setFillColor(sf::Color(0, 200, 0));

		eatAppleSound.setBuffer(eatAppleSoundBuffer);
		gameOverSound.setBuffer(gameOverSoundBuffer);
		gameWinSound.setBuffer(gameWinSoundBuffer);
	}

	void GameStatePlayingData::HandleWindowEvent(const sf::Event& event)
	{
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				Application::Instance().GetGame().PushGameState(GameStateType::ExitDialog, false);
			}
		}
	}

	void GameStatePlayingData::Update(float timeDelta)
	{
		auto platform = std::dynamic_pointer_cast<Platform>(gameObjects[0]);
		auto ball = std::dynamic_pointer_cast<Ball>(gameObjects[1]);
		
		bool isGameFinished = false;

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			platform->SetDirection(PlatformDirection::Right);
			platform->Update(timeDelta);
			if (!isGameStart)
			{
				ball->SetDirection(PlatformDirection::Right);
				ball->SetSpeedVector(Ball::GetBallDirectionVector(PlatformDirection::Right));
				ball->Update(timeDelta);
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			platform->SetDirection(PlatformDirection::Left);
			platform->Update(timeDelta);
			if (!isGameStart)
			{
				ball->SetDirection(PlatformDirection::Left);
				ball->SetSpeedVector(Ball::GetBallDirectionVector(PlatformDirection::Left));
				ball->Update(timeDelta);
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
		{
			if (!isGameStart)
			{
				isGameStart = true;
				ball->SetSpeedVector(sf::Vector2f{ 200.f, -200.f });
				ball->speed = BALL_SPEED;
			}
		}

		if (isGameStart)
		{
			ball->Update(timeDelta);

			sf::Vector2f ballVec = ball->GetSpeedVector();

			sf::Vector2f ballPos = ball->GetPosition();

			if (ball->GetPosition().x <= 0 || ball->GetPosition().x >= SCREEN_WIDTH)
			{
				ball->SetSpeedVector(sf::Vector2f{ -ballVec.x, ballVec.y });
			}
			else if (ball->GetPosition().y <= 0)
			{
				ball->SetSpeedVector(sf::Vector2f{ ballVec.x, -ballVec.y });
			}
			else if (ball->GetPosition().y >= SCREEN_HEGHT)
			{
				isGameFinished = true;
			}

			platform->CheckCollision(ball);

			for (auto& obj : gameObjects)
			{
				auto block = std::dynamic_pointer_cast<Block>(obj);
				if (block && block->CheckCollision(ball))
				{
					gameObjects.erase(
						std::remove_if(gameObjects.begin(), gameObjects.end(),
							[](const auto& obj) {
								auto block = std::dynamic_pointer_cast<Block>(obj);
								return block && block->GetHitCount() == 0;
							}),
						gameObjects.end()
					);
					break;
				}
			}

		}
		
		if (isGameFinished) 
		{
			gameOverSound.play();
			isGameStart = false;
			Application::Instance().GetGame().PushGameState(GameStateType::GameOver, false);
		}
		else if (gameObjects.size() == 2)
		{
			gameWinSound.play();
			isGameStart = false;
			Application::Instance().GetGame().PushGameState(GameStateType::GameWin, false);
		}
	}

	void GameStatePlayingData::Draw(sf::RenderWindow& window)
	{
		window.draw(background);
		
		for (auto&& object : gameObjects)
		{
			object->Draw(window);
		}
	}

	void GameStatePlayingData::CreatBlocks()
	{
		std::vector<int> types;
		for (int i = 0; i < 10; i++) types.push_back(0);
		for (int i = 0; i < 10; i++) types.push_back(1);
		for (int i = 0; i < 10; i++) types.push_back(2);

		unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
		std::default_random_engine engine(seed);

		std::shuffle(types.begin(), types.end(), engine);

		std::vector<std::shared_ptr<GameObject>> allBlocks;

		int index = 0;
		for (int row = 0; row < 3; row++)
		{
			for (int col = 0; col < 10; col++)
			{
				if (types[index] == 0)
				{
					allBlocks.emplace_back(std::make_shared<Block>(sf::Vector2f{ PLATFORM_WIDTH / 2.f + PLATFORM_WIDTH * col, PLATFORM_HIGHT / 2 + PLATFORM_HIGHT * row }));
				}
				else if (types[index] == 1)
				{
					allBlocks.emplace_back(std::make_shared<DurableBlock>(sf::Vector2f{ PLATFORM_WIDTH / 2.f + PLATFORM_WIDTH * col, PLATFORM_HIGHT / 2 + PLATFORM_HIGHT * row }));
				}
				else if (types[index] == 2)
				{
					allBlocks.emplace_back(std::make_shared<GlassBlock>(sf::Vector2f{ PLATFORM_WIDTH / 2.f + PLATFORM_WIDTH * col, PLATFORM_HIGHT / 2 + PLATFORM_HIGHT * row }));
				}

				index += 1;
			}
		}

		gameObjects.insert(gameObjects.end(), std::make_move_iterator(allBlocks.begin()), std::make_move_iterator(allBlocks.end()));
	}
}
