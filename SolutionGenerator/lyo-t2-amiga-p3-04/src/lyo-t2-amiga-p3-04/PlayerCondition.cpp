#include "PlayerCondition.h"

#include "GameScene.h"
#include "PlayerCondition.h"

bool PlayerCondition_HasNoBall::OnTest(Player* owner)
{
	return owner->HasBall();
}
