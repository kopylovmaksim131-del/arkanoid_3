#include "DurableBlock.h"

namespace ArkanoidGame
{
	DurableBlock::DurableBlock(const sf::Vector2f& blockPosition) : Block(blockPosition)
	{
		hitCount = 3;
	}

	void DurableBlock::OnHit()
	{
		hitCount -= 1;
		sprite.setColor(blockColors[hitCount]);
	}
}
