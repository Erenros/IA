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

	pGreenTeam[1] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[1]->SetPosition(width * 0.18, height * 0.15, 0.5f, 0.5f);

	pGreenTeam[2] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[2]->SetPosition(width * 0.25, height * 0.5, 0.5f, 0.5f);

	pGreenTeam[3] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[3]->SetPosition(width * 0.18, height * 0.85, 0.5f, 0.5f);

	pGreenTeam[4] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[4]->SetPosition(width * 0.05, height * 0.90, 0.5f, 0.5f);

	// initialisation des joueurs rouges
	pRedTeam[0] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[0]->SetPosition(width - width * 0.05, height * 0.1, 0.5f, 0.5f);	

	pRedTeam[1] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[1]->SetPosition(width - width * 0.18, height * 0.15, 0.5f, 0.5f);

	pRedTeam[2] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[2]->SetPosition(width - width * 0.25, height * 0.5, 0.5f, 0.5f);

	pRedTeam[3] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[3]->SetPosition(width - width * 0.18, height * 0.85, 0.5f, 0.5f);

	pRedTeam[4] = CreateEntity<Player>(playerRadius, sf::Color::Red);
	pRedTeam[4]->SetPosition(width - width * 0.05, height * 0.90, 0.5f, 0.5f);

	// initialisation de la balle
	pBall = CreateEntity<Ball>(ballRadius, sf::Color::Yellow);

	sf::Vector2f posBall = pGreenTeam[2]->GetPosition(0.5f, 0.5f);

	pBall->SetPosition(posBall.x, posBall.y);

	pEntitySelected = nullptr;


	// zones des buts

	//mAreas[0] = { 100, 0, 1180, 720 };
	mAreas[0] = { 1180, 0, 1280, 720 };
	mAreas[1] = { 0, 0, 100, 720 };
	mAreas[2] = { 0, 0, 100, 720 }; // sert a rien a premiere vus mais permet d'avoir des lanes invisibles
	// lane du terrain
	
	mAreas[3] = { 0, 240, 1280, 240 };
	mAreas[4] = { 0, 480, 1280, 480 };

}

void GameScene::OnUpdate()
{
	sf::Vector2f ballPos = pBall->GetPosition(0.f, 0.f);

	// Pas depasser les lanes
	if (pGreenTeam[0]->GetPosition().y > mAreas[3].yMin) {
		pGreenTeam[0]->SetPosition(pGreenTeam[0]->GetPosition().x, 240, 0.5f);
	}

	if (pGreenTeam[1]->GetPosition().y > mAreas[3].yMin) {
		pGreenTeam[1]->SetPosition(pGreenTeam[1]->GetPosition().x, 240, 0.5f);
	}

	if (pGreenTeam[2]->GetPosition().y < mAreas[3].yMin) {
		pGreenTeam[2]->SetPosition(pGreenTeam[2]->GetPosition().x, 240, 0.5f);
	}

	if (pGreenTeam[2]->GetPosition().y > mAreas[4].yMin) {
		pGreenTeam[2]->SetPosition(pGreenTeam[2]->GetPosition().x, 480, 0.5f);
	}

	if (pGreenTeam[3]->GetPosition().y < mAreas[4].yMin) {
		pGreenTeam[3]->SetPosition(pGreenTeam[3]->GetPosition().x, 480, 0.5f);
	}

	if (pGreenTeam[4]->GetPosition().y < mAreas[4].yMin) {
		pGreenTeam[4]->SetPosition(pGreenTeam[4]->GetPosition().x, 480, 0.5f);
	}

	for (int i = 0; i < 5; ++i) {
			// Zone de but droite (mAreas[0])
		if (pGreenTeam[i]->GetPosition().x <= mAreas[0].xMax && pGreenTeam[i]->GetPosition().x >= mAreas[0].xMin &&
			ballPos.x <= mAreas[0].xMax && ballPos.x >= mAreas[0].xMin) {
			std::cout << "Essai de l'equipe verte !" << std::endl;
			ResetPositions();
			break;
			// Zone de but gauche (mAreas[1])
		} else if (pRedTeam[i]->GetPosition().x <= mAreas[1].xMax && pRedTeam[i]->GetPosition().x >= mAreas[1].xMin &&
			ballPos.x <= mAreas[1].xMax && ballPos.x >= mAreas[1].xMin) {
			std::cout << "Essai de l'equipe rouge !" << std::endl;
			ResetPositions();
			break;
		}
	}

	if (pEntitySelected != nullptr)
	{
		sf::Vector2f position = pEntitySelected->GetPosition(0.f, 0.f);
		float radius = pEntitySelected->GetRadius();
		float space = 10;
		//Debug::DrawRectangle(position.x - space, position.y - space, radius * 2 + space * 2, radius * 2 + space * 2, sf::Color::White);
	}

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


	for (int i = 0; i < 3; i++)
	{
		const AABB& aabb = mAreas[i];

		Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax - aabb.xMin, aabb.yMax - aabb.yMin, sf::Color::White);
	}
}

int GameScene::GetClickedArea(int x, int y) const
{
	for (int i = 0; i < 3; i++)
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
	if (pEntity->IsInside(x, y) == false)
		return;

	sf::Vector2f newPosition = pEntity->GetPosition();
	pBall->SetPosition(newPosition.x, newPosition.y);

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
		for (size_t i = 0; i < sizeof(pGreenTeam) / sizeof(pGreenTeam)[0]; i++)
		{
			ThrowBall(pGreenTeam[i], event.mouseButton.x, event.mouseButton.y);
			ThrowBall(pRedTeam[i], event.mouseButton.x, event.mouseButton.y);
		}
	}
}
void GameScene::ResetPositions()
{
	int width = GetWindowWidth();
	int height = GetWindowHeight();

	pGreenTeam[0]->GoToPosition(width * 0.05, height * 0.1f, 0.5f);
	pGreenTeam[0]->SetPosition(width * 0.05, height * 0.1, 0.5f, 0.5f);
	pGreenTeam[1]->GoToPosition(width * 0.18, height * 0.15, 0.5f);
	pGreenTeam[1]->SetPosition(width * 0.18, height * 0.15, 0.5f, 0.5f);
	pGreenTeam[2]->GoToPosition(width * 0.25, height * 0.5, 0.5f);
	pGreenTeam[2]->SetPosition(width * 0.25, height * 0.5, 0.5f, 0.5f);
	pGreenTeam[3]->GoToPosition(width * 0.18, height * 0.85, 0.5f);
	pGreenTeam[3]->SetPosition(width * 0.18, height * 0.85, 0.5f, 0.5f);
	pGreenTeam[4]->SetPosition(width * 0.05, height * 0.90, 0.5f);
	pGreenTeam[4]->SetPosition(width * 0.05, height * 0.90, 0.5f, 0.5f);

	pRedTeam[0]->GoToPosition(width * 0.05, height * 0.1f, 0.5f);
	pRedTeam[0]->SetPosition(width - width * 0.05, height * 0.1, 0.5f, 0.5f);
	pRedTeam[1]->GoToPosition(width * 0.18, height * 0.15, 0.5f);
	pRedTeam[1]->SetPosition(width - width * 0.18, height * 0.15, 0.5f, 0.5f);
	pRedTeam[2]->GoToPosition(width * 0.25, height * 0.5, 0.5f);
	pRedTeam[2]->SetPosition(width - width * 0.25, height * 0.5, 0.5f, 0.5f);
	pRedTeam[3]->GoToPosition(width * 0.18, height * 0.85, 0.5f);
	pRedTeam[3]->SetPosition(width - width * 0.18, height * 0.85, 0.5f, 0.5f);
	pRedTeam[4]->SetPosition(width * 0.05, height * 0.90, 0.5f);
	pRedTeam[4]->SetPosition(width - width * 0.05, height * 0.90, 0.5f, 0.5f);

	sf::Vector2f posBall = pGreenTeam[2]->GetPosition(0.5f, 0.5f);
	pBall->SetPosition(posBall.x, posBall.y);
}

