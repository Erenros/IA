#pragma once

#include "Entity.h"
#include "StateMachine.h"
#include "PlayerAction.h"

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
    float mBoostDuration = 3.0f;

public:
    Player(float radius, const sf::Color& color);

    const char* GetStateName(State state) const;

    bool HasBall() const {
        return mHasBall;
    }

    void SetHasBall(bool hasBall) {
        mHasBall = hasBall;
    }

protected:
    void OnUpdate() override;
    void OnCollision(Entity* pCollidedWith) override;

    friend class PlayerAction_Scoring;
};
