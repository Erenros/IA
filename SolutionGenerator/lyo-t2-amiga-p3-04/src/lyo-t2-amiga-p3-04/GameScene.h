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

	Player* pBallOwner = nullptr;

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
	sf::Vector2f m_targetPosition[10];  // Pour suivre la destination de chaque joueur (supposons 10 joueurs max)
	bool m_isPlayerMoving[10];          // Pour suivre si un joueur est en mouvement
	//void MovePlayerToPosition(Player* pPlayer, int x, int y, float speed);


public:
	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	//bool IsPositionAvailableForPlayer(Player* pPlayer, int x, int y);
	void OnUpdate() override;
	void HandlePlayerCollision(Player* pPlayer1, Player* pPlayer2);
	void Balancing();
	void ResetPositions();

	Player** GetGreenPlayer() { return pGreenTeam; }
	Player** GetRedPlayer() { return pRedTeam; }
	Ball* GetBall() { return pBall; }

};

