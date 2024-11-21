#pragma once

#include "Entity.h"
#include "StateMachine.h"
#include "PlayerAction.h"
#include "PlayerCondition.h"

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
    float mBoostDuration = 1.0f;
    bool mImu = false;

public:
    Player(float radius, const sf::Color& color);

    const char* GetStateName(State state) const;

    bool HasBall() const {
        return mHasBall;
    }

    void SetHasBall(bool hasBall) {
        mHasBall = hasBall;
    }

    bool GetmImu() const {
        return mImu;
    }

    void SetImu(bool mimu) {
        mImu = mimu;
    }


    float DistanceTo(Player* other) const;

protected:
    void OnUpdate() override;
    void OnCollision(Entity* pCollidedWith) override;
  
    friend class PlayerAction_Idle;
    friend class PlayerAction_Passing;
    friend class PlayerAction_Scoring;
    friend class PlayerAction_Following;
    friend class PlayerAction_Intercepting;

    friend class PlayerCondition_TeamHasBall;
    friend class PlayerCondition_HasBall;
    friend class PlayerCondition_PassBall;
  
};
