#include "Ball.h"
#include "Block.h"

namespace ArkanoidGame
{
	sf::Texture* Ball::texture = nullptr;

	void Ball::LoadTexture()
	{
		texture = new sf::Texture();
		assert(texture->loadFromFile(TEXTURES_PATH + "Ball.png"));
	}

	void Ball::Init()
	{
		InitSprite(sprite, BALL_SIZE, BALL_SIZE, *texture);
		sprite.setPosition(pos.x, pos.y);
		speed = INITIAL_SPEED;
	}

	void Ball::Update(float timeDelta)
	{
		float shift = speed * timeDelta;
		const sf::Vector2f newDirection = speedVector * shift / BALL_SIZE;
		sprite.setPosition(sprite.getPosition() + newDirection);
	}

	void Ball::SetDirection(PlatformDirection dir)
	{
		direction = dir;
	}

	sf::Vector2f Ball::GetBallDirectionVector(PlatformDirection direction)
	{
		sf::Vector2f result;

		switch (direction)
		{
		case PlatformDirection::Right:
		{
			result = { BALL_SIZE, 0.f };
			break;
		}
		case PlatformDirection::Left:
		{
			result = { -BALL_SIZE, 0.f };
			break;
		}
		}

		return result;
	}

	sf::Vector2f Ball::GetSpeedVector()
	{
		return speedVector;
	}

	void Ball::SetSpeedVector(const sf::Vector2f& v)
	{
		speedVector.x = v.x;
		speedVector.y = v.y;
	}

	void Ball::Draw(sf::RenderWindow& window)
	{
		window.draw(sprite);
	}

	void Ball::SetCollisionParam(bool isPlatform, float platformPos, bool isGlassBlock)
	{
		isCollisionWithPlatform = isPlatform;
		platformPosX = platformPos;
		isCollisionWithGlassBlock = isGlassBlock;
	}

	void Ball::OnHit()
	{
		if (isCollisionWithPlatform)
		{
			sf::Vector2f ballPos = sprite.getPosition();
			SetSpeedVector(sf::Vector2f{ (ballPos.x - platformPosX) * 4.f, -speedVector.y });
			isCollisionWithPlatform = false;
			platformPosX = 0.f;
		}
		else if (isCollisionWithGlassBlock)
		{
			isCollisionWithGlassBlock = false;
		}
		else
		{
			SetSpeedVector(sf::Vector2f{ speedVector.x, -speedVector.y });
		}
	}

	bool Ball::GetCollision(std::shared_ptr<Collidable> collidable) const
	{
		return false;
	}
}

