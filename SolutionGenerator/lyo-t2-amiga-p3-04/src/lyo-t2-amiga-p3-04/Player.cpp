#include "Player.h"
#include "GameScene.h"

Player::Player(float radius, const sf::Color& color) : Entity(radius, color), mStateMachine(this, State::Count)
{

	SetTag(GameScene::Tag::PLAYER);
}

const char* Player::GetStateName(State state) const
{
	switch (state)
	{
	case Idle: return "Idle";
	case Passing: return "Passing";
	case Scoring: return "Scoring";
	case Following: return "Following";
	case Intercepting: return "Intercepting";
	default: return "Unknown";
	}
}

void Player::OnUpdate()
{
	//mStateMachine.Update();
}

void Player::OnCollision(Entity* pCollidedWith)
{
}
sf::Vector2f Player::GetSpeed() const
{
	return PSpeed;
}