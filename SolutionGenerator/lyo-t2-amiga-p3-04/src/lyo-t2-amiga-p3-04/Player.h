#pragma once

#include "Entity.h"
#include "StateMachine.h"

class Player : public Entity {

	StateMachine<Player> mStateMachine;

	enum State
	{
		Idle,
		Passing,
		Scoring,
		Following,
		Intercepting,

		Count
	};

	bool mHasBall = false;

public:

	Player(float radius, const sf::Color& color);
	bool HasBall() const { return mHasBall; }
	void SetHasBall(bool hasBall) { mHasBall = hasBall; }
	
	const char* GetStateName(State state) const;
	sf::Vector2f PSpeed ;
	sf::Vector2f GetSpeed() const;

protected:
	void OnUpdate() override;
	void OnCollision(Entity* pCollidedWith) override;
	
};