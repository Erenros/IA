#include "PlayerCondition.h"

#include "GameScene.h"
#include "PlayerCondition.h"

bool PlayerCondition_TeamHasBall::OnTest(Player* owner)
{
    GameScene* scene = owner->GetScene<GameScene>();

    bool isGreen = owner->IsTag(GameScene::Tag::GREEN_TEAM);

    Player** players = isGreen ? scene->GetGreenPlayer() : scene->GetRedPlayer();

    for (int i = 0; i < 5; i++)
    {
        if (players[i]->HasBall())
            return true;
    }

    return false;
}

bool PlayerCondition_HasBall::OnTest(Player* owner)
{
	return owner->HasBall();
}

bool PlayerCondition_PassBall::OnTest(Player* owner)
{
    GameScene* scene = owner->GetScene<GameScene>();

    bool isGreen = owner->IsTag(GameScene::Tag::GREEN_TEAM);
    Player** players = isGreen ? scene->GetGreenPlayer() : scene->GetRedPlayer();

    sf::Vector2f posOwner = owner->GetPosition();
    float minDistance = 100.0f;  // distance minimale a laquelle un coequipier doit etre pour passer la balle

    // parcours les joueurs de l'équipe du joueur actuel
    for (int i = 0; i < 5; i++)
    {
        Player* player = players[i];

        if (player == owner) continue;  // ignore le joueur lui-même

        float distanceBetween = owner->DistanceTo(player);  // calcule la distance entre le joueur et ses coequipiers

        if (distanceBetween == 0) continue; 

        if (distanceBetween < minDistance) {
            return true;
        }
    }

    return false;
}
