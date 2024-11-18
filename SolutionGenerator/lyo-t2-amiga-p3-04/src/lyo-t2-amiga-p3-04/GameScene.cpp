#include "GameScene.h"

#include "Plant.h"
#include "Zombie.h"
#include "Debug.h"

void GameScene::OnInitialize()
{
	int width = GetWindowWidth();
	int height = GetWindowHeight();

	float plantRadius = 30.f;
	float plantHeight = plantRadius * 2;
	float spaceBetweenPlants = 20;

	float totalHeight = (spaceBetweenPlants * 2) + (plantHeight * 3);
	float spacing = height - totalHeight;

	float startX = plantRadius * 2;
	float startY = plantRadius + (spacing / 2);

	Plant* GreenTeam[5];
	Plant* RedTeam[5];

	GreenTeam[0] = CreateEntity<Plant>(plantRadius, sf::Color::Green);
	GreenTeam[0]->SetPosition(65, 60, 0.5f, 0.5f);
	GreenTeam[0]->SetAreaIndex(1);

	GreenTeam[1] = CreateEntity<Plant>(plantRadius, sf::Color::Green);
	GreenTeam[1]->SetPosition(180, 90, 0.5f, 0.5f);
	GreenTeam[1]->SetAreaIndex(1);

	GreenTeam[2] = CreateEntity<Plant>(plantRadius, sf::Color::Green);
	GreenTeam[2]->SetPosition(250, 360, 0.5f, 0.5f);
	GreenTeam[2]->SetAreaIndex(1);

	GreenTeam[3] = CreateEntity<Plant>(plantRadius, sf::Color::Green);
	GreenTeam[3]->SetPosition(180, 630, 0.5f, 0.5f);
	GreenTeam[3]->SetAreaIndex(1);

	GreenTeam[4] = CreateEntity<Plant>(plantRadius, sf::Color::Green);
	GreenTeam[4]->SetPosition(65, 660, 0.5f, 0.5f);
	GreenTeam[4]->SetAreaIndex(1);

	RedTeam[0] = CreateEntity<Plant>(plantRadius, sf::Color::Red);
	RedTeam[0]->SetPosition(1280 - 65, 60, 0.5f, 0.5f);
	RedTeam[0]->SetAreaIndex(2);

	RedTeam[1] = CreateEntity<Plant>(plantRadius, sf::Color::Red);
	RedTeam[1]->SetPosition(1280 - 180, 90, 0.5f, 0.5f);
	RedTeam[1]->SetAreaIndex(2);

	RedTeam[2] = CreateEntity<Plant>(plantRadius, sf::Color::Red);
	RedTeam[2]->SetPosition(1280 - 250, 360, 0.5f, 0.5f);
	RedTeam[2]->SetAreaIndex(2);

	RedTeam[3] = CreateEntity<Plant>(plantRadius, sf::Color::Red);
	RedTeam[3]->SetPosition(1280 - 180, 630, 0.5f, 0.5f);
	RedTeam[3]->SetAreaIndex(2);

	RedTeam[4] = CreateEntity<Plant>(plantRadius, sf::Color::Red);
	RedTeam[4]->SetPosition(1280 - 65, 660, 0.5f, 0.5f);
	RedTeam[4]->SetAreaIndex(2);

	mAreas[0] = { 0, 0, 100, 720 };
	mAreas[1] = { 0, 0, 1180, 720 };
	//pInstance->CreateWindow(1280, 720, "PVZ");
	//for (int i = 0; i < 3; i++) 
	//{
	//	pPlants[i] = CreateEntity<Plant>(plantRadius, sf::Color::Green);
	//	pPlants[i]->SetPosition(startX, startY, 0.5f, 0.5f);
	//	pPlants[i]->SetAreaIndex(i);

	//	pPlants[i] = CreateEntity<Plant>(plantRadius, sf::Color::Red);
	//	pPlants[i]->SetPosition(500, startY, 0.5f, 0.5f);
	//	pPlants[i]->SetAreaIndex(i);

	//	int xMin = startX + plantHeight;
	//	int yMin = startY - plantRadius;
	//	int xMax = width - 80;
	//	int yMax = startY + plantRadius;

	//	mAreas[i] = { xMin, yMin, xMax, yMax };

	//	startY += plantHeight + spaceBetweenPlants;
	//}
}

void GameScene::OnUpdate()
{
	for (int i = 0; i < 3; i++)
	{
		const AABB& aabb = mAreas[i];

		Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax - aabb.xMin, aabb.yMax - aabb.yMin, sf::Color::Red);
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

void GameScene::OnEvent(const sf::Event& event)
{
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	int index = GetClickedArea(event.mouseButton.x, event.mouseButton.y);

	if(index == -1)
		return;

	const AABB* clickedArea = &mAreas[index];

	int y = clickedArea->yMin + (clickedArea->yMax - clickedArea->yMin) / 2;

	Zombie* pZombie = CreateEntity<Zombie>(25, sf::Color::Red);
	pZombie->SetPosition(event.mouseButton.x, y, 0.5f, 0.5f);
	pZombie->SetLane(index);

	mLaneZombieCount[index]++;
}

bool GameScene::IsZombieInArea(int index) const
{
	_ASSERT(index >= 0 && index < 3);

	return mLaneZombieCount[index] > 0;
}

void GameScene::OnDestroyZombie(int lane)
{
	_ASSERT(lane >= 0 && lane < 3);
	if(mLaneZombieCount[lane] > 0)
		return;

	mLaneZombieCount[lane]--;
}