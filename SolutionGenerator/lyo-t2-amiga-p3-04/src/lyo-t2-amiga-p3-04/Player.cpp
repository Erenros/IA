#include "Player.h"
#include "GameScene.h"

#include "PlayerAction.h"
#include "PlayerCondition.h"

Player::Player(float radius, const sf::Color& color) : Entity(radius, color), mStateMachine(this, State::Count)
{
    // IDLE (Attente ou sans balle)
    {
        Behaviour<Player>* pIdle = mStateMachine.CreateBehaviour(State::Idle);
        pIdle->AddAction(new PlayerAction_Idle());

        //-> SCORING
        {
            auto transition = pIdle->CreateTransition(State::Scoring);

            auto condition = transition->AddCondition<PlayerCondition_HasNoBall>();
            condition->expected = false;
        }
        //-> FOLLOWING
        {
            auto transitionToScoring = pIdle->CreateTransition(State::Following);
            transitionToScoring->AddCondition<PlayerCondition_HasNoBall>();
        }
        //-> INTERCEPTING
        {
            auto transition = pIdle->CreateTransition(State::Following);
            auto condition1= transition->AddCondition<PlayerCondition_HasNoBall>();
            condition1->expected = false;
        }
    }

    // PASSING (Le joueur passe la balle)
    {
        Behaviour<Player>* pPassing = mStateMachine.CreateBehaviour(State::Passing);
        pPassing->AddAction(new PlayerAction_Idle());
        //-> FOLLOWING
        {
            auto transitionToScoring = pPassing->CreateTransition(State::Following);
            transitionToScoring->AddCondition<PlayerCondition_HasNoBall>();
        }
        //-> INTERCEPTING
        {
            auto transition = pPassing->CreateTransition(State::Following);
            auto condition = transition->AddCondition<PlayerCondition_HasNoBall>();
            condition->expected = false;
        }
    }

    // SCORING (Le joueur tente de marquer)
    {
        Behaviour<Player>* pScoring = mStateMachine.CreateBehaviour(State::Scoring);
        pScoring->AddAction(new PlayerAction_Scoring());

        //-> INTERCEPTING
        {
        auto transition = pScoring->CreateTransition(State::Following);
        auto condition = transition->AddCondition<PlayerCondition_HasNoBall>();
        condition->expected = false;
        }
        //-> FOLLOWING
        {
            auto transitionToScoring = pScoring->CreateTransition(State::Following);
            transitionToScoring->AddCondition<PlayerCondition_HasNoBall>();
        }
    }

    // FOLLOWING (Le coéquipier suit le joueur porteur de balle)
    {
        Behaviour<Player>* pFollowing = mStateMachine.CreateBehaviour(State::Following);
        pFollowing->AddAction(new PlayerAction_Scoring());
        //-> SCORING
        {
            auto transition = pFollowing->CreateTransition(State::Scoring);

            auto condition = transition->AddCondition<PlayerCondition_HasNoBall>();
            condition->expected = false;
        }
        //-> INTERCEPTING
        {
            auto transitionToScoring = pFollowing->CreateTransition(State::Intercepting);
            transitionToScoring->AddCondition<PlayerCondition_HasNoBall>();
        }
    }

    // INTERCEPTING (L'adversaire tente d'intercepter la passe)
    {
        Behaviour<Player>* pIntercepting = mStateMachine.CreateBehaviour(State::Intercepting);
        pIntercepting->AddAction(new PlayerAction_Scoring());
        //-> SCORING
        {
            auto transition = pIntercepting->CreateTransition(State::Scoring);

            auto condition = transition->AddCondition<PlayerCondition_HasNoBall>();
            condition->expected = false;
        }
        //-> FOLLOWING
        {
            auto transitionToScoring = pIntercepting->CreateTransition(State::Following);
            transitionToScoring->AddCondition<PlayerCondition_HasNoBall>();
        }
    }

	mStateMachine.SetState(State::Scoring);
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

	//Debug::DrawText(position.x, position.y - 50, stateName, 0.5f, 0.5f, sf::Color::Red);

	mStateMachine.Update();
}

void Player::OnCollision(Entity* pCollidedWith)
{

}
