#include "Ball.h"
#include "GameScene.h"

Ball::Ball(float radius, const sf::Color& color) : Entity(radius, color)
{
    SetTag(GameScene::Tag::BALL);
}

void Ball::SetIsThrowing(bool isThrowing)
{
    mIsThrowing = isThrowing;
}

bool Ball::IsThrowing() const
{
    return mIsThrowing;
}

void Ball::OnUpdate()
{
    Entity::OnUpdate();

    if (mIsThrowing && mSpeed <= 0.f)
    {
        mIsThrowing = false;
    }
}

void Ball::OnCollision(Entity* pCollidedWith)
{
    if (!mIsThrowing) {
        sf::Vector2f position = pCollidedWith->GetPosition(0.5f, 0.5f);
        this->SetPosition(position.x, position.y, 0.5f, 0.5f);
    }
}
