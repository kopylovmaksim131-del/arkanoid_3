#include "Platform.h"
#include "Ball.h"

namespace ArkanoidGame
{
	sf::Texture* Platform::texture = nullptr;
	
	void Platform::LoadTexture()
	{
		texture = new sf::Texture();
		assert(texture->loadFromFile(TEXTURES_PATH + "Platform.png"));
	}

	void Platform::Init()
	{
		InitSprite(sprite, PLATFORM_WIDTH, PLATFORM_HIGHT, *texture);
		sprite.setPosition(pos.x, pos.y);
		speed = INITIAL_SPEED;
	}

	void Platform::Update(float timeDelta)
	{
		float shift = speed * timeDelta;
		const sf::Vector2f newDirection = Platform::GetPlatformDirectionVector(direction) * shift / PLATFORM_WIDTH;
		sprite.setPosition(sprite.getPosition() + newDirection);
	}

	void Platform::SetDirection(PlatformDirection dir)
	{
		direction = dir;
	}

	sf::Vector2f Platform::GetPlatformDirectionVector(PlatformDirection direction)
	{
		sf::Vector2f result;

		switch (direction)
		{
		case PlatformDirection::Right:
		{
			result = { PLATFORM_WIDTH, 0.f };
			break;
		}
		case PlatformDirection::Left:
		{
			result = { -PLATFORM_WIDTH, 0.f };
			break;
		}
		}

		return result;
	}

	void Platform::Draw(sf::RenderWindow& window)
	{
		window.draw(sprite);
	}

	void Platform::OnHit()
	{

	}

	bool Platform::GetCollision(std::shared_ptr<Collidable> collidable) const
	{
		sf::Vector2f platformPos = sprite.getPosition();
		auto ball = std::dynamic_pointer_cast<Ball>(collidable);
		sf::Vector2f ballPos = ball->GetPosition();
		if (fabs(ballPos.x - platformPos.x) <= (PLATFORM_WIDTH / 2.f) + (BALL_SIZE / 2.f) &&
			fabs(ballPos.y - platformPos.y) <= (PLATFORM_HIGHT / 2.f) + (BALL_SIZE / 2.f))
		{
			ball->SetCollisionParam(true, platformPos.x, false);
			return true;
		}
		return false;
	}
}
