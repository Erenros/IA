#pragma once

#include "GameManager.h"

#include <list>

class Player;
class Ball;

namespace sf
{
	class Event;
}

struct AABB
{
	int xMin;
	int yMin;
	int xMax;
	int yMax;
};

class GameScene : public Scene
{

	Player* pEntitySelected;

	Player* pGreenTeam[5];
	Player* pRedTeam[5];

	Ball* pBall;

	int mGreenTeamPoint = 0;
	int mRedTeamPoint = 0;
	int mRandBall = 2;
	int mRandTeam = 1;

public:
	enum Tag
	{
		GREEN_TEAM,
		RED_TEAM,
		PLAYER,
		BALL
	};

	AABB mAreas[5];

private:
	int GetClickedArea(int x, int y) const;
	void TrySetSelectedEntity(Player* pEntity, int x, int y);
	void ThrowBall(Player* pEntity, int x, int y);


public:
	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;
	void Balancing();
	void ResetPositions();

};

