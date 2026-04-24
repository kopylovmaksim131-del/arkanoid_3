#pragma once
#include <SFML/Graphics.hpp>

namespace ArkanoidGame
{
	class GameObject
	{
	public:
		virtual void Init() = 0;
		virtual void Update(float deltaTime) = 0;
		virtual void Draw(sf::RenderWindow& window) = 0;

		const sf::Vector2f& GetPosition() { return sprite.getPosition(); };
		const sf::FloatRect& GetRect() const { return sprite.getGlobalBounds(); };

	protected:
		sf::Sprite sprite;
	};
}