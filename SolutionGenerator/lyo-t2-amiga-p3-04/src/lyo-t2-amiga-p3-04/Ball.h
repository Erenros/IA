#pragma once

#include "Entity.h"
#include "StateMachine.h"

class Ball : public Entity {
public:
    Ball(float radius, const sf::Color& color);

    void SetIsThrowing(bool isThrowing);
    bool IsThrowing() const;
protected:
    void OnUpdate() override;
    void OnCollision(Entity* pCollidedWith) override;

private:
    bool mIsThrowing = false;
};
