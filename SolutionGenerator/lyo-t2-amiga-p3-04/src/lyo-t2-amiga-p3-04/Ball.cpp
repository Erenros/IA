#include "Ball.h"
#include "GameScene.h"

Ball::Ball(float radius, const sf::Color& color) : Entity(radius, color)
{
	SetTag(GameScene::Tag::BALL);
}

void Ball::OnUpdate()
{
}

void Ball::OnCollision(Entity* pCollidedWith)
{
	if (!mIsThrowing) {
		sf::Vector2f position = pCollidedWith->GetPosition(0.5f, 0.5f);
		this->SetPosition(position.x, position.y, 0.5f, 0.5f);
	}
}