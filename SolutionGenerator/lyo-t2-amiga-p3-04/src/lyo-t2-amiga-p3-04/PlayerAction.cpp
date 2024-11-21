#include "PlayerAction.h"
#include "Player.h"

#include "GameScene.h"
#include "GameManager.h"
#include "Ball.h"

#include <iostream>
#include <vector>

// --- PlayerAction_Idle ---
void PlayerAction_Idle::Start(Player* pPlayer)
{
}

void PlayerAction_Idle::Update(Player* pPlayer)
{
}

void PlayerAction_Idle::End(Player* pPlayer)
{
}
//// --- PlayerAction_Passing ---
//void PlayerAction_Passing::Start(Player* pPlayer)
//{
//}
//
//void PlayerAction_Passing::Update(Player* pPlayer)
//{
//}
//
//void PlayerAction_Passing::End(Player* pPlayer)
//{
//}

// --- PlayerAction_Scoring ---
void PlayerAction_Scoring::Start(Player* pPlayer)
{
    mBoostTimer = 0;
	pPlayer->SetImu(true);

    if (pPlayer->IsTag(GameScene::Tag::GREEN_TEAM)) {
        pPlayer->SetDirection(1, 0, 150);
    }
    else {
        pPlayer->SetDirection(-1, 0, 150);
    }
}

void PlayerAction_Scoring::Update(Player* pPlayer)
{
	mBoostTimer += GameManager::Get()->GetDeltaTime();

	if (mBoostTimer >= pPlayer->mBoostDuration) {
		pPlayer->SetSpeed(100.0F);
		pPlayer->SetImu(false);
	}

	// deplacer uniquement si le joueur possede la balle
	if (pPlayer->HasBall()) {
		if (pPlayer->IsTag(GameScene::Tag::GREEN_TEAM)) {
			pPlayer->SetDirection(1, 0, 150);  // deplacer direction positive
		}
		else {
			pPlayer->SetDirection(-1, 0, 150);  // deplacer direction négative
		}
	}
}

void PlayerAction_Scoring::End(Player* pPlayer)
{
}

// --- PlayerAction_Following ---
void PlayerAction_Following::Start(Player* pPlayer)
{
}

void PlayerAction_Following::Update(Player* pPlayer)
{
	GameScene* scene = pPlayer->GetScene<GameScene>();

	float tolerance = 5.0f;
	if (pPlayer->IsTag(GameScene::Tag::GREEN_TEAM))
	{
		if (scene->GetBall()->GetPosition().x - pPlayer->GetRadius() * 3 > pPlayer->GetPosition().x + tolerance)
		{
			pPlayer->SetDirection(1, 0, 100);
		}
		else if (scene->GetBall()->GetPosition().x - pPlayer->GetRadius() * 3 < pPlayer->GetPosition().x + tolerance)
		{
			pPlayer->SetDirection(-1, 0, 100);
		}
	}
	else
	{
		if (scene->GetBall()->GetPosition().x + pPlayer->GetRadius() * 3 < pPlayer->GetPosition().x + tolerance)
		{
			pPlayer->SetDirection(-1, 0, 100);
		}
		else if (scene->GetBall()->GetPosition().x + pPlayer->GetRadius() * 3 > pPlayer->GetPosition().x + tolerance)
		{
			pPlayer->SetDirection(1, 0, 100);
		}
	}
}

void PlayerAction_Following::End(Player* pPlayer)
{

}

// --- PlayerAction_Intercepting ---
void PlayerAction_Intercepting::Start(Player* pPlayer)
{
}

void PlayerAction_Intercepting::Update(Player* pPlayer)
{
	GameScene* scene = pPlayer->GetScene<GameScene>();

	sf::Vector2f position = scene->GetBall()->GetPosition();

	pPlayer->GoToPosition(position.x, position.y, 100);
}

void PlayerAction_Intercepting::End(Player* pPlayer)
{
}