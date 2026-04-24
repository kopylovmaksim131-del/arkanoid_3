#pragma once
#include <SFML/Graphics.hpp>
#include <list>
#include <assert.h>
#include <array>
#include "GameSettings.h"
#include "Sprite.h"
#include "GameObject.h"
#include "Collidable.h"

namespace ArkanoidGame
{
	class Ball;

	enum class PlatformDirection
	{
		Right = 0,
		Left
	};

	class Platform : public GameObject, public Collidable
	{
	public:
		void Init() override;
		void Update(float timeDelta) override;
		void Draw(sf::RenderWindow& window) override;
		bool GetCollision(std::shared_ptr<Collidable> collidable) const override;

		void SetDirection(PlatformDirection dir);
		static sf::Texture* texture;
		static void LoadTexture();
		static sf::Vector2f GetPlatformDirectionVector(PlatformDirection dir);

	private:
		void OnHit();
		float speed = 0.f; 
		PlatformDirection direction = PlatformDirection::Right;
		sf::Vector2f pos { SCREEN_WIDTH / 2.f, SCREEN_HEGHT - 20.f };
	};
}
