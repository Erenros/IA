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
    switch (mStateMachine.GetCurrentState())
    {
    case Idle:
        // Fait rien lol
        break;

    case Passing:
        // Passe la balle
        break;

    case Scoring:
        // Veux marquer un but
        break;

    case Following:
        // Suis le joueur qui as la balle
        break;

    case Intercepting:
        // Veux intercepter la balle
        break;

    default:
        break;
    }
}

void Player::OnCollision(Entity* pCollidedWith)
{
	if (mStateMachine.GetCurrentState() == Intercepting)
	{
		// Logique d'interception
	}

	// Appel de la collision de la classe de base
	Entity::OnCollision(pCollidedWith);
}