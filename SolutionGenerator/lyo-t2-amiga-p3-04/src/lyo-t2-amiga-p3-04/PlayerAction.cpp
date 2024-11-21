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
  /*  mBoostTimer = 0;

    if (pPlayer->IsTag(GameScene::Tag::GREEN_TEAM)) {
        pPlayer->SetDirection(1, 0, 150);
    }
    else {
        pPlayer->SetDirection(-1, 0, 150);
    }*/
}

void PlayerAction_Scoring::Update(Player* pPlayer)
{
	//mBoostTimer += GameManager::Get()->GetDeltaTime();

	//if (mBoostTimer >= pPlayer->mBoostDuration)
	//	pPlayer->SetSpeed(100.0F);

	//// Se déplacer uniquement si le joueur possède la balle
	//if (pPlayer->HasBall()) {
	//	if (pPlayer->IsTag(GameScene::Tag::GREEN_TEAM)) {
	//		pPlayer->SetDirection(1, 0, 100);  // Déplacer dans la direction positive
	//	}
	//	else {
	//		pPlayer->SetDirection(-1, 0, 100);  // Déplacer dans la direction négative
	//	}
	//}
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
	sf::Vector2f ballPosition = scene->GetBall()->GetPosition();
	sf::Vector2f playerPosition = pPlayer->GetPosition(0.5f, 0.5f);

	// Calcul manuel de la distance entre le joueur et la balle
	float dx = ballPosition.x - playerPosition.x;
	float dy = ballPosition.y - playerPosition.y;
	float distance = std::sqrt(dx * dx + dy * dy);

	// Si le joueur est proche de la balle, on arrête le mouvement
	if (distance < 10.0f) { // Seuil de proximité à ajuster
		pPlayer->SetDirection(0, 0, 0); // Stopper le joueur
	}
	else {
		pPlayer->GoToPosition(ballPosition.x, ballPosition.y, 100); // Continuer à suivre la balle
	}
}


void PlayerAction_Intercepting::End(Player* pPlayer)
{
}
