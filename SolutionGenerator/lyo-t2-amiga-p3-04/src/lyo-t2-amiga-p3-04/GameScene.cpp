#include "GameScene.h"

#include "Player.h"
#include "Ball.h"

#include "Debug.h"
#include <iostream>

void GameScene::OnInitialize()
{
	int width = GetWindowWidth();
	int height = GetWindowHeight();

	float playerRadius = 25.f;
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
	pBall = CreateEntity<Ball>(ballRadius, sf::Color::White);

	sf::Vector2f posBall = pGreenTeam[2]->GetPosition(0.5f, 0.5f);

	pBall->SetPosition(posBall.x, posBall.y);

	pEntitySelected = nullptr;


	// zones du terrain
	for (int i = 0; i < 3; i++)
	{

		int xMin = startX;
		int yMin = startY;
		int xMax = (i != 1) ? width * 0.1 : width * 0.9;
		int yMax = height;

		mAreas[i] = { xMin, yMin, xMax, yMax };

		startX += xMax;
	}
}

void GameScene::OnUpdate()
{

	if (pEntitySelected != nullptr)
	{
		sf::Vector2f position = pEntitySelected->GetPosition(0.f, 0.f);
		float radius = pEntitySelected->GetRadius();
		float space = 10;
		Debug::DrawRectangle(position.x - space, position.y - space, radius * 2 + space * 2, radius * 2 + space * 2, sf::Color::Green);
	}

	for (int i = 0; i < 3; i++)
	{
		const AABB& aabb = mAreas[i];

		Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax - aabb.xMin, aabb.yMax - aabb.yMin, sf::Color::Yellow);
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