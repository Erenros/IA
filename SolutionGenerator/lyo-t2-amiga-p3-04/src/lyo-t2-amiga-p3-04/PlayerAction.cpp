#include "PlayerAction.h"
#include "Player.h"

#include "GameScene.h"
#include "GameManager.h"
#include "Ball.h"

#include <iostream>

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
//    mPassTimer = 0.0f;  // Initialisation du timer pour la passe
//}
//
//void PlayerAction_Passing::Update(Player* pPlayer)
//{
//    mPassTimer += GameManager::Get()->GetDeltaTime();  // Mise à jour du timer avec le temps écoulé
//
//    if (mPassTimer < pPlayer->GetPassDuration())
//        return;  // Si le temps de passe n'est pas encore écoulé, attendre
//
//    // Une fois le temps de passe écoulé, effectuer la passe
//    GameScene* pScene = pPlayer->GetScene<GameScene>();
//    Player* pTeammate = pScene->GetNearestTeammateWithoutBall(pPlayer);
//
//    if (pTeammate)
//    {
//        pScene->PassBallTo(pPlayer, pTeammate);  // Passe la balle au coéquipier
//    }
//}
//
//void PlayerAction_Passing::End(Player* pPlayer)
//{
//    // Action de fin de la passe (peut-être réinitialiser le timer ou autre)
//    mPassTimer = 0.0f;
//}






// --- PlayerAction_Scoring ---
void PlayerAction_Scoring::Start(Player* pPlayer)
{
    mBoostTimer = 0;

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

    if (mBoostTimer >= pPlayer->mBoostDuration)
        pPlayer->SetSpeed(100.0F);

    if (pPlayer->IsTag(GameScene::Tag::GREEN_TEAM)) {
        pPlayer->SetDirection(1, 0, 100);
    }
    else {
        pPlayer->SetDirection(-1, 0, 100);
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
//
//
//
//
//
//
//// --- PlayerAction_Intercepting ---
//void PlayerAction_Intercepting::Start(Player* pPlayer)
//{
//    // Démarre l'action d'interception
//    // Cela pourrait inclure l'approche du joueur en possession de la balle.
//}
//
//void PlayerAction_Intercepting::Update(Player* pPlayer)
//{
//    // Tenter d'intercepter le joueur adverse en possession de la balle
//    GameScene* pScene = pPlayer->GetScene<GameScene>();
//    Player* pOpponentWithBall = pScene->GetOpponentWithBall(pPlayer);
//
//    if (pOpponentWithBall)
//    {
//        // Se dirige vers le joueur adverse pour essayer d'intercepter la balle
//        pPlayer->MoveTowards(pOpponentWithBall->GetPosition());
//
//        // Logique d'interception (à personnaliser selon la mécanique du jeu)
//        if (pPlayer->IsCloseTo(pOpponentWithBall))
//        {
//            pScene->TryIntercept(pPlayer, pOpponentWithBall);
//        }
//    }
//}
//
//void PlayerAction_Intercepting::End(Player* pPlayer)
//{
//    // Fin de l'action d'interception
//    // Par exemple, le joueur pourrait retourner à un état de suivi ou d'attente
//    pPlayer->StopInterception();
//}
