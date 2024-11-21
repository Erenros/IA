#include "Player.h"
#include "GameScene.h"

#include "PlayerAction.h"
#include "PlayerCondition.h"

#include "Debug.h"

#include <iostream>

Player::Player(float radius, const sf::Color& color) : Entity(radius, color), mStateMachine(this, State::Count)
{
    SetTag(GameScene::Tag::PLAYER);

    // IDLE (Attente ou sans balle)
    {
        Behaviour<Player>* pIdle = mStateMachine.CreateBehaviour(State::Idle);
        pIdle->AddAction(new PlayerAction_Idle());

        // -> SCORING : Le joueur possède la balle
        {
            auto transition = pIdle->CreateTransition(State::Scoring);
            transition->AddCondition<PlayerCondition_HasBall>();
        }

        // -> FOLLOWING : L'équipe possède la balle, mais pas le joueur
        {
            auto transition = pIdle->CreateTransition(State::Following);
            transition->AddCondition<PlayerCondition_TeamHasBall>();
        }

        // -> INTERCEPTING : L'adversaire possède la balle
        {
            auto transition = pIdle->CreateTransition(State::Intercepting);
            auto condition1 = transition->AddCondition<PlayerCondition_TeamHasBall>();
            condition1->expected = false;  // On veut vérifier que l'adversaire a bien la balle
        }
    }

    // PASSING (Le joueur passe la balle)
    {
        Behaviour<Player>* pPassing = mStateMachine.CreateBehaviour(State::Passing);
        pPassing->AddAction(new PlayerAction_Idle());

        // -> IDLE (Retour à l'état de base avant toute autre action)
        {
            auto transition = pPassing->CreateTransition(State::Idle);
            transition->AddCondition<PlayerCondition_TeamHasBall>(); // Retour à Idle avant de repasser à Following ou autre
        }

        // -> FOLLOWING : L'équipe conserve la balle
        {
            auto transition = pPassing->CreateTransition(State::Following);
            transition->AddCondition<PlayerCondition_TeamHasBall>();
        }

        // -> INTERCEPTING : L'adversaire récupère la balle
        {
            auto transition = pPassing->CreateTransition(State::Intercepting);
            auto condition = transition->AddCondition<PlayerCondition_TeamHasBall>();
            condition->expected = false;  // L'équipe a perdu la balle
        }
    }

    // SCORING (Le joueur tente de marquer)
    {
        Behaviour<Player>* pScoring = mStateMachine.CreateBehaviour(State::Scoring);
        pScoring->AddAction(new PlayerAction_Scoring());

        // -> IDLE (Retour à l'état de base avant toute autre action)
        {
            auto transition = pScoring->CreateTransition(State::Idle);
            auto condition = transition->AddCondition<PlayerCondition_HasBall>();
            condition->expected = false;  // A perdu la balle
        }

        // -> INTERCEPTING : L'adversaire prend la balle
        {
            auto transition = pScoring->CreateTransition(State::Intercepting);
            auto condition = transition->AddCondition<PlayerCondition_TeamHasBall>();
            condition->expected = false;  // L'équipe a perdu la balle
        }
    }

    // FOLLOWING (Le joueur suit le porteur de balle)
    {
        Behaviour<Player>* pFollowing = mStateMachine.CreateBehaviour(State::Following);
        pFollowing->AddAction(new PlayerAction_Scoring());

        // -> SCORING : Le joueur récupère la balle
        {
            auto transition = pFollowing->CreateTransition(State::Scoring);
            transition->AddCondition<PlayerCondition_HasBall>();
        }

        // -> INTERCEPTING : L'adversaire prend la balle
        {
            auto transition = pFollowing->CreateTransition(State::Intercepting);
            auto condition = transition->AddCondition<PlayerCondition_TeamHasBall>();
            condition->expected = false;  // L'équipe a perdu la balle
        }
    }

    // INTERCEPTING (L'adversaire tente d'intercepter la passe)
    {
        Behaviour<Player>* pIntercepting = mStateMachine.CreateBehaviour(State::Intercepting);
        pIntercepting->AddAction(new PlayerAction_Scoring());

        // -> IDLE (Retour à l'état de base avant toute autre action)
        {
            auto transition = pIntercepting->CreateTransition(State::Idle);
            transition->AddCondition<PlayerCondition_TeamHasBall>(); // Retour à Idle avant de repasser à Following ou autre
        }

        // -> SCORING : Le joueur intercepte la balle
        {
            auto transition = pIntercepting->CreateTransition(State::Scoring);
            transition->AddCondition<PlayerCondition_HasBall>();
        }

        // -> FOLLOWING : L'équipe récupère la balle
        {
            auto transition = pIntercepting->CreateTransition(State::Following);
            transition->AddCondition<PlayerCondition_TeamHasBall>();
        }
    }



	mStateMachine.SetState(State::Idle);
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

    const sf::Vector2f& position = GetPosition();
    const char* stateName = GetStateName((Player::State)mStateMachine.GetCurrentState());

    Debug::DrawText(position.x, position.y - 40, stateName, 0.5f, 0.5f, sf::Color::Red);
    //std::cout << stateName << std::endl;

    mStateMachine.Update();
}

void Player::OnCollision(Entity* pCollidedWith)
{

}

float Player::DistanceTo(Player* other) const
{
    float dx = GetPosition().x - other->GetPosition().x;
    float dy = GetPosition().y - other->GetPosition().y;
    return std::sqrt(dx * dx + dy * dy);
}