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

    const char* GetStateName(State state) const;

protected:
    void OnUpdate() override;
    void OnCollision(Entity* pCollidedWith) override;
};
