#pragma once

#include "Action.h"
#include "Player.h"

class Player;

class PlayerAction_Idle : public Action<Player>
{
public:
    void Start(Player* pPlayer) override;
    void Update(Player* pPlayer) override;
    void End(Player* pPlayer) override;
};
//
//class PlayerAction_Passing : public Action<Player>
//{
//    float mPassTimer = 0.0f;  // Timer pour gérer le temps de passe
//
//public:
//    void Start(Player* pPlayer) override;
//    void Update(Player* pPlayer) override;
//    void End(Player* pPlayer) override;
//};

class PlayerAction_Scoring : public Action<Player>
{
    float mBoostTimer = 0.0f;
public:
    void Start(Player* pPlayer) override;
    void Update(Player* pPlayer) override;
    void End(Player* pPlayer) override;

    friend Player;
};

//class PlayerAction_Following : public Action<Player>
//{
//public:
//    void Start(Player* pPlayer) override {}
//    void Update(Player* pPlayer) override;
//    void End(Player* pPlayer) override {}
//};
//
//class PlayerAction_Intercepting : public Action<Player>
//{
//public:
//    void Start(Player* pPlayer) override {}
//    void Update(Player* pPlayer) override;
//    void End(Player* pPlayer) override {}
//};
