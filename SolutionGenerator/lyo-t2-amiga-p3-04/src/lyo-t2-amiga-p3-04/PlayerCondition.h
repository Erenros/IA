#pragma once

#include "Condition.h"
#include "Player.h"

class Player;

class PlayerCondition_TeamHasBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};

class PlayerCondition_HasBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};

class PlayerCondition_PassBall : public Condition<Player>
{
public:
	bool OnTest(Player* owner) override;
};