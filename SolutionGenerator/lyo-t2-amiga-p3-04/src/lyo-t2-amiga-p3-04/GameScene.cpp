#include "GameScene.h"

#include "Player.h"
#include "Ball.h"

#include "Debug.h"
#include <iostream>

void GameScene::OnInitialize()
{
	int width = GetWindowWidth();
	int height = GetWindowHeight();

	float playerRadius = 30.f;
	float playerHeight = playerRadius * 2;

	float ballRadius = 10.f;

	float startX = 0;
	float startY = 0;

	// initialisation des joueurs verts
	pGreenTeam[0] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[0]->SetPosition(width * 0.05, height * 0.1, 0.5f, 0.5f);
	pGreenTeam[0]->SetTag(GREEN_TEAM);
	//pGreenTeam[0]->SetHasBall(false);	

	pGreenTeam[1] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[1]->SetPosition(width * 0.18, height * 0.15, 0.5f, 0.5f);
	pGreenTeam[1]->SetTag(GREEN_TEAM);
	//pGreenTeam[1]->SetHasBall(false);

	pGreenTeam[2] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[2]->SetPosition(width * 0.25, height * 0.5, 0.5f, 0.5f);
	pGreenTeam[2]->SetTag(GREEN_TEAM);
	//pGreenTeam[2]->SetHasBall(true);
	

	pGreenTeam[3] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[3]->SetPosition(width * 0.18, height * 0.85, 0.5f, 0.5f);
	pGreenTeam[3]->SetTag(GREEN_TEAM);
	//pGreenTeam[3]->SetHasBall(false);
	

	pGreenTeam[4] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[4]->SetPosition(width * 0.05, height * 0.90, 0.5f, 0.5f);
	pGreenTeam[4]->SetTag(GREEN_TEAM);
	//pGreenTeam[4]->SetHasBall(false);
	

	// initialisation des joueurs rouges
	pRedTeam[0] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[0]->SetPosition(width - width * 0.05, height * 0.1, 0.5f, 0.5f);
	pRedTeam[0]->SetTag(RED_TEAM);
	

	pRedTeam[1] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[1]->SetPosition(width - width * 0.18, height * 0.15, 0.5f, 0.5f);
	pRedTeam[1]->SetTag(RED_TEAM);
	

	pRedTeam[2] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[2]->SetPosition(width - width * 0.25, height * 0.5, 0.5f, 0.5f);
	pRedTeam[2]->SetTag(RED_TEAM);
	

	pRedTeam[3] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[3]->SetPosition(width - width * 0.18, height * 0.85, 0.5f, 0.5f);
	pRedTeam[3]->SetTag(RED_TEAM);
	

	pRedTeam[4] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[4]->SetPosition(width - width * 0.05, height * 0.90, 0.5f, 0.5f);
	pRedTeam[4]->SetTag(RED_TEAM);
	

	// initialisation de la balle
	pBall = CreateEntity<Ball>(ballRadius, sf::Color::Yellow);

	sf::Vector2f posBall = pGreenTeam[2]->GetPosition(0.5f, 0.5f);

	pBall->SetPosition(posBall.x, posBall.y);

	pEntitySelected = nullptr;
	pPlayerWithBall = nullptr;


	// zones des buts

	mAreas[0] = { 1180, 0, 1280, 720 };
	mAreas[1] = { 0, 0, 100, 720 };
	// lane du terrain
	
	mAreas[2] = { 0, 240, 1280, 240 };
	mAreas[3] = { 0, 480, 1280, 480 };

}
void GameScene::TransferBall(Player* newOwner)
{
	std::cout << "jdiapifaj" <<std::endl;
	// detache la balle de l'ancien propriétaire
	for (int i = 0; i < 5; ++i)
	{
		std::cout << "jdiapifaj2" << std::endl;
		if (pGreenTeam[i]->HasBall())
			pGreenTeam[i]->SetHasBall(false);
		if (pRedTeam[i]->HasBall())
			pRedTeam[i]->SetHasBall(false);
	}

	// attache la balle au nouveau proprio
	newOwner->SetHasBall(true);
	sf::Vector2f newPos = newOwner->GetPosition(0.5f, 0.5f);
	pBall->SetPosition(newPos.x, newPos.y);
	pBall->SetIsThrowing(false);

	std::cout << "La balle est maintenant avec un joueur de l equipe "
		<< (newOwner->IsTag(GREEN_TEAM) ? "verte" : "rouge") << "." << std::endl;
}

void GameScene::OnUpdate()
{
	Balancing();
	sf::Vector2f ballPos = pBall->GetPosition(0.f, 0.f);

	if (pBall->IsThrowing())
	{
		// verifie les collisions avec les joueurs pour savoir si la balle a été attrapée
		for (int i = 0; i < 5; ++i)
		{
			if (pBall->IsColliding(pGreenTeam[i]) || pBall->IsColliding(pRedTeam[i]))
			{
				std::cout << "Balle attrapée " << std::endl;

				// attacher la balle au joueur
				pBall->SetIsThrowing(false);
				sf::Vector2f interceptPos = pBall->GetPosition(0.5f, 0.5f);
				pBall->GoToPosition(interceptPos.x, interceptPos.y, 0.5f);

				// associe la balle au joueur qui l'a attrapee
				if (pBall->IsColliding(pGreenTeam[i]))
					pPlayerWithBall = pGreenTeam[i];
				else
					pPlayerWithBall = pRedTeam[i];
			}
		}
	}

	// gere les collisions entre le joueur ayant la balle et les joueurs adverses
	Player* ballOwner = nullptr;
	for (int i = 0; i < 5; ++i)
	{

		if (pBall->IsColliding(pGreenTeam[i]))
		{
			
			ballOwner = pGreenTeam[i];
			
			break;
		}
		else if (pBall->IsColliding(pRedTeam[i]))
		{
			ballOwner = pRedTeam[i];
			break;
		}
	}

	if (ballOwner)
	{
		for (int i = 0; i < 5; ++i)
		{
			
			if (ballOwner->IsTag(GREEN_TEAM) && pRedTeam[i]->IsColliding(ballOwner))
			{
				std::cout << "Collision avec un joueur rouge, transfert de balle !" << std::endl;
				TransferBall(pRedTeam[i]);  
			}
			else if (ballOwner->IsTag(RED_TEAM) && pGreenTeam[i]->IsColliding(ballOwner))
			{
				std::cout << "Collision avec un joueur vert, transfert de balle !" << std::endl;
				TransferBall(pGreenTeam[i]); 
			}
		}
	}

	const int maxIterations = 5;
	int iterations = 0;
	bool collisionDetected = true;

	while (collisionDetected && iterations < maxIterations)
	{
		collisionDetected = false;

		// gere les collisions entre les joueurs 
		for (int i = 0; i < 5; ++i)
		{
			for (int j = i + 1; j < 5; ++j)
			{
				if (pGreenTeam[i]->IsColliding(pGreenTeam[j]))
				{
					std::cout << "Collision détectée avec un joueur vert : " << i << std::endl;
					HandlePlayerCollision(pGreenTeam[i], pGreenTeam[j]);
					collisionDetected = true;
				}
			}

			for (int j = i + 1; j < 5; ++j)
			{
				if (pRedTeam[i]->IsColliding(pRedTeam[j]))
				{
					std::cout << "Collision détectée avec un joueur rouge : " << i << std::endl;
					HandlePlayerCollision(pRedTeam[i], pRedTeam[j]);
					collisionDetected = true;
				}
			}

			for (int j = 0; j < 5; ++j)
			{
				if (pGreenTeam[i]->IsColliding(pRedTeam[j]))
				{
					std::cout << "Collision détectée entre adversaire : " << i << std::endl;
					HandlePlayerCollision(pGreenTeam[i], pRedTeam[j]);
					collisionDetected = true;
				}
			}
		}

		iterations++;
	}
	
	// Zone de but et autres contrôles
	for (int i = 0; i < 5; ++i) {
		// Zone de but droite (mAreas[0])
		if (pGreenTeam[i]->GetPosition().x <= mAreas[0].xMax && pGreenTeam[i]->GetPosition().x >= mAreas[0].xMin &&
			ballPos.x <= mAreas[0].xMax && ballPos.x >= mAreas[0].xMin) {
			std::cout << "Essai de l'equipe verte !" << std::endl;
			mGreenTeamPoint += 5;
			std::cout << "Point de l'équipe verte: " << mGreenTeamPoint << std::endl;
			std::cout << "Point de l'équipe rouge: " << mRedTeamPoint << std::endl;
			ResetPositions();
			break;
			// Zone de but gauche (mAreas[1])
		}
		else if (pRedTeam[i]->GetPosition().x <= mAreas[1].xMax && pRedTeam[i]->GetPosition().x >= mAreas[1].xMin &&
			ballPos.x <= mAreas[1].xMax && ballPos.x >= mAreas[1].xMin) {
			std::cout << "Essai de l'equipe rouge !" << std::endl;
			mRedTeamPoint += 5;
			std::cout << "Point de l'équipe verte: " << mGreenTeamPoint << std::endl;
			std::cout << "Point de l'équipe rouge: " << mRedTeamPoint << std::endl;
			ResetPositions();
			break;
		}
	}

	for (int i = 0; i < 4; i++)
	{
		const AABB& aabb = mAreas[i];

		Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax - aabb.xMin, aabb.yMax - aabb.yMin, sf::Color::White);
	}
}

void GameScene::HandlePlayerCollision(Player* pPlayer1, Player* pPlayer2)
{
	sf::Vector2f pos1 = pPlayer1->GetPosition(0.f, 0.f);
	sf::Vector2f pos2 = pPlayer2->GetPosition(0.f, 0.f);

	// calcule distance entre deux joueurs
	sf::Vector2f direction = pos1 - pos2;
	float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
	float minDistance = pPlayer1->GetRadius() + pPlayer2->GetRadius();

	// if les joueurs se chevauchent
	if (distance < minDistance)
	{
		// calcule le vecteur de separation
		sf::Vector2f overlap = direction / distance * (minDistance - distance);

		// deplace les joueurs pour qu ils ne se chevauchent plus
		// les deplace dans des directions opposees
		pPlayer1->SetSpeed(0.1);
		pPlayer1->SetPosition(pos1.x + overlap.x, pos1.y + overlap.y, 0.01, 0.01);
		pPlayer1->SetSpeed(0.1);
		pPlayer2->SetPosition(pos2.x - overlap.x, pos2.y - overlap.y, 0.01, 0.01);

		}
}

void GameScene::Balancing()
{
	const float circleRadius = 50.f;
	const int segments = 36;

	for (int i = 0; i < 5; i++)
	{
		float radiusGreen = pGreenTeam[i]->GetRadius();
		sf::Vector2f playerPosGreen = pGreenTeam[i]->GetPosition(0.f, 0.f);
		sf::Vector2f circleCenterGreen = sf::Vector2f(playerPosGreen.x + radiusGreen, playerPosGreen.y + radiusGreen);

		for (int j = 0; j < segments; j++)
		{
			float angle1 = (j * 2 * 3.14159265359f) / segments;
			float angle2 = ((j + 1) * 2 * 3.14159265359f) / segments;

			sf::Vector2f point1(
				circleCenterGreen.x + circleRadius * cos(angle1),
				circleCenterGreen.y + circleRadius * sin(angle1)
			);

			sf::Vector2f point2(
				circleCenterGreen.x + circleRadius * cos(angle2),
				circleCenterGreen.y + circleRadius * sin(angle2)
			);

			Debug::DrawLine(point1.x, point1.y, point2.x, point2.y, sf::Color::Magenta);
		}

		float radiusRed = pRedTeam[i]->GetRadius();
		sf::Vector2f playerPosRed = pRedTeam[i]->GetPosition(0.f, 0.f);
		sf::Vector2f circleCenterRed = sf::Vector2f(playerPosRed.x + radiusRed, playerPosRed.y + radiusRed);

		for (int j = 0; j < segments; j++)
		{
			float angle1 = (j * 2 * 3.14159265359f) / segments;
			float angle2 = ((j + 1) * 2 * 3.14159265359f) / segments;

			sf::Vector2f point1(
				circleCenterRed.x + circleRadius * cos(angle1),
				circleCenterRed.y + circleRadius * sin(angle1)
			);

			sf::Vector2f point2(
				circleCenterRed.x + circleRadius * cos(angle2),
				circleCenterRed.y + circleRadius * sin(angle2)
			);

			Debug::DrawLine(point1.x, point1.y, point2.x, point2.y, sf::Color::Magenta);
		}
	}

	// Pas depasser les lanes
	if (pGreenTeam[0]->GetPosition().y > mAreas[2].yMin) {
		pGreenTeam[0]->SetPosition(pGreenTeam[0]->GetPosition().x, 240, 0.5f);
	}

	if (pGreenTeam[1]->GetPosition().y > mAreas[2].yMin) {
		pGreenTeam[1]->SetPosition(pGreenTeam[1]->GetPosition().x, 240, 0.5f);
	}

	if (pGreenTeam[2]->GetPosition().y < mAreas[2].yMin) {
		pGreenTeam[2]->SetPosition(pGreenTeam[2]->GetPosition().x, 240, 0.5f);
	}

	if (pGreenTeam[2]->GetPosition().y > mAreas[3].yMin) {
		pGreenTeam[2]->SetPosition(pGreenTeam[2]->GetPosition().x, 480, 0.5f);
	}

	if (pGreenTeam[3]->GetPosition().y < mAreas[3].yMin) {
		pGreenTeam[3]->SetPosition(pGreenTeam[3]->GetPosition().x, 480, 0.5f);
	}

	if (pGreenTeam[4]->GetPosition().y < mAreas[3].yMin) {
		pGreenTeam[4]->SetPosition(pGreenTeam[4]->GetPosition().x, 480, 0.5f);
	}

	if (pRedTeam[0]->GetPosition().y > mAreas[2].yMin) {
		pRedTeam[0]->SetPosition(pRedTeam[0]->GetPosition().x, 240, 0.5f);
	}

	if (pRedTeam[1]->GetPosition().y > mAreas[2].yMin) {
		pRedTeam[1]->SetPosition(pRedTeam[1]->GetPosition().x, 240, 0.5f);
	}

	if (pRedTeam[2]->GetPosition().y < mAreas[2].yMin) {
		pRedTeam[2]->SetPosition(pRedTeam[2]->GetPosition().x, 240, 0.5f);
	}

	if (pRedTeam[2]->GetPosition().y > mAreas[3].yMin) {
		pRedTeam[2]->SetPosition(pRedTeam[2]->GetPosition().x, 480, 0.5f);
	}

	if (pRedTeam[3]->GetPosition().y < mAreas[3].yMin) {
		pRedTeam[3]->SetPosition(pRedTeam[3]->GetPosition().x, 480, 0.5f);
	}

	if (pRedTeam[4]->GetPosition().y < mAreas[3].yMin) {
		pRedTeam[4]->SetPosition(pRedTeam[4]->GetPosition().x, 480, 0.5f);
	}
}

int GameScene::GetClickedArea(int x, int y) const
{
	for (int i = 0; i < 4; i++)
	{
		const AABB* aabb = &mAreas[i];

		if (x >= aabb->xMin && x <= aabb->xMax && y >= aabb->yMin && y <= aabb->yMax)
			return i;
	}

	return -1;
}

void GameScene::TrySetSelectedEntity(Player* pEntity, int x, int y)
{
	if (pEntity->IsInside(x, y) == false)
		return;

	pEntitySelected = pEntity;

}

void GameScene::ThrowBall(Player* pEntity, int x, int y)
{
	if (!pEntity->IsInside(x, y))  
		return;

	if (pEntitySelected != nullptr)
	{
		
		sf::Vector2f currentPlayerPos = pEntitySelected->GetPosition(0.f, 0.f);
		sf::Vector2f targetPlayerPos = pEntity->GetPosition(0.f, 0.f);

		bool isGreenTeam = pEntitySelected->IsTag(GREEN_TEAM); 

		if (isGreenTeam)
		{
			// si equipe est green, X doit etre plus petit
			if (targetPlayerPos.x < currentPlayerPos.x)
			{
				pBall->SetPosition(currentPlayerPos.x, currentPlayerPos.y, 0.5f, 0.5f);
				if (pBall->GoToPosition(x, y, 300.f))  
				{
					pBall->SetIsThrowing(true); 
				}
				else
				{
					std::cout << "Impossible de lancer la balle." << std::endl;
				}
			}
			else
			{
				std::cout << "Le joueur n'est pas derrière." << std::endl;
			}
		}
		else
		{
			// si equipe = red X doit etre plus grand
			if (targetPlayerPos.x > currentPlayerPos.x)
			{
				pBall->SetPosition(currentPlayerPos.x, currentPlayerPos.y, 0.5f, 0.5f);
				if (pBall->GoToPosition(x, y, 300.f)) 
				{
					pBall->SetIsThrowing(true);  
				}
				else
				{
					std::cout << "Impossible de lancer la balle." << std::endl;
				}
			}
			else
			{
				std::cout << "Le joueur n'est pas derrière." << std::endl;
			}
		}
	}
}



void GameScene::OnEvent(const sf::Event& event)
{
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Left) {
		for (size_t i = 0; i < sizeof(pGreenTeam) / sizeof(pGreenTeam)[0]; i++)
		{
			TrySetSelectedEntity(pGreenTeam[i], event.mouseButton.x, event.mouseButton.y);
			TrySetSelectedEntity(pRedTeam[i], event.mouseButton.x, event.mouseButton.y);
		}
	}

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{
		if (pEntitySelected != nullptr)
		{
			pEntitySelected->GoToPosition(event.mouseButton.x, event.mouseButton.y, 100.f);
		}
	}

	if (event.mouseButton.button == sf::Mouse::Button::Middle) {
        if (pEntitySelected != nullptr)
        {
            for (size_t i = 0; i < sizeof(pGreenTeam) / sizeof(pGreenTeam[0]); i++)
            {
                // Appeler ThrowBall pour chaque joueur
                ThrowBall(pGreenTeam[i], event.mouseButton.x, event.mouseButton.y);
                ThrowBall(pRedTeam[i], event.mouseButton.x, event.mouseButton.y);
            }
        }
    }
}
void GameScene::ResetPositions()
{
	int width = GetWindowWidth();
	int height = GetWindowHeight();

	pGreenTeam[0]->SetSpeed(0.0f);
	pGreenTeam[0]->SetPosition(width * 0.05, height * 0.1, 0.5f, 0.5f);
	pGreenTeam[1]->SetSpeed(0.0f);
	pGreenTeam[1]->SetPosition(width * 0.18, height * 0.15, 0.5f, 0.5f);
	pGreenTeam[2]->SetSpeed(0.0f);
	pGreenTeam[2]->SetPosition(width * 0.25, height * 0.5, 0.5f, 0.5f);
	pGreenTeam[3]->SetSpeed(0.0f);
	pGreenTeam[3]->SetPosition(width * 0.18, height * 0.85, 0.5f, 0.5f);
	pGreenTeam[4]->SetSpeed(0.0f);
	pGreenTeam[4]->SetPosition(width * 0.05, height * 0.90, 0.5f, 0.5f);

	pRedTeam[0]->SetSpeed(0.0f);
	pRedTeam[0]->SetPosition(width - width * 0.05, height * 0.1, 0.5f, 0.5f);
	pRedTeam[1]->SetSpeed(0.0f);
	pRedTeam[1]->SetPosition(width - width * 0.18, height * 0.15, 0.5f, 0.5f);
	pRedTeam[2]->SetSpeed(0.0f);
	pRedTeam[2]->SetPosition(width - width * 0.25, height * 0.5, 0.5f, 0.5f);
	pRedTeam[3]->SetSpeed(0.0f);
	pRedTeam[3]->SetPosition(width - width * 0.18, height * 0.85, 0.5f, 0.5f);
	pRedTeam[4]->SetSpeed(0.0f);
	pRedTeam[4]->SetPosition(width - width * 0.05, height * 0.90, 0.5f, 0.5f);

	pPlayerWithBall = nullptr;

	mRandBall = std::rand() % 5;
	mRandTeam = std::rand() % 2;
	if (mRandTeam == 1) {
		sf::Vector2f posBall = pGreenTeam[mRandBall]->GetPosition(0.5f, 0.5f);
		pBall->SetPosition(posBall.x, posBall.y);
	}
	else {
		sf::Vector2f posBall = pRedTeam[mRandBall]->GetPosition(0.5f, 0.5f);
		pBall->SetPosition(posBall.x, posBall.y);
	}
}

