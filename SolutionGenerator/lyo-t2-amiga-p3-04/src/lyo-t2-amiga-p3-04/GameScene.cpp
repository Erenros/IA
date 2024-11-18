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

	float ballRadius = 15.f;


	float startX = 0;
	float startY = 0;

	// initialisation des joueurs verts
	pGreenTeam[0] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[0]->SetPosition(width * 0.05, height * 0.1, 0.5f, 0.5f);

	pGreenTeam[1] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[1]->SetPosition(width * 0.18, height * 0.15, 0.5f, 0.5f);

	pGreenTeam[2] = CreateEntity<Player>(playerRadius, sf::Color::Green);
	pGreenTeam[2]->SetPosition(width * 0.5, height * 0.5, 0.5f, 0.5f);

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
//bool GameScene::CheckPlayerCollisions(Player* pPlayer)
//{
//	for (size_t i = 0; i < sizeof(pGreenTeam) / sizeof(pGreenTeam)[0]; i++)
//	{
//		if (pPlayer != pGreenTeam[i] && pPlayer->IsColliding(pGreenTeam[i]))
//			return true;
//	}
//	for (size_t i = 0; i < sizeof(pRedTeam) / sizeof(pRedTeam)[0]; i++)
//	{
//		if (pPlayer != pRedTeam[i] && pPlayer->IsColliding(pRedTeam[i]))
//			return true;
//	}
//	return false;
//}
bool GameScene::IsPositionAvailableForPlayer(Player* pPlayer, int x, int y)
{
	// Créer une copie du joueur pour vérifier la collision sans changer la position actuelle
	sf::Vector2f newPosition(x, y);

	// Créer une copie du joueur pour tester la nouvelle position
	Player tempPlayer = *pPlayer;
	tempPlayer.SetPosition(newPosition.x, newPosition.y);

	// Vérifier les collisions avec les autres joueurs (y compris l'équipe adverse)
	for (size_t i = 0; i < sizeof(pGreenTeam) / sizeof(pGreenTeam)[0]; i++)
	{
		if (pPlayer != pGreenTeam[i] && pPlayer->IsColliding(pGreenTeam[i]))
			return false; // Collision détectée avec un joueur vert
	}

	for (size_t i = 0; i < sizeof(pRedTeam) / sizeof(pRedTeam)[0]; i++)
	{
		if (pPlayer != pRedTeam[i] && pPlayer->IsColliding(pRedTeam[i]))
			return false; // Collision détectée avec un joueur rouge
	}

	return true; // Aucun chevauchement détecté
}

//void GameScene::OnUpdate()
//{
//
//	if (pEntitySelected != nullptr)
//	{
//		sf::Vector2f position = pEntitySelected->GetPosition(0.f, 0.f);
//		float radius = pEntitySelected->GetRadius();
//		float space = 10;
//		//Debug::DrawRectangle(position.x - space, position.y - space, radius * 2 + space * 2, radius * 2 + space * 2, sf::Color::Green);
//	}
//
//	for (int i = 0; i < 3; i++)
//	{
//		const AABB& aabb = mAreas[i];
//
//		//Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax - aabb.xMin, aabb.yMax - aabb.yMin, sf::Color::Yellow);
//	}
//}

void GameScene::OnUpdate()
{
	// Mettre à jour le mouvement des joueurs
	for (int i = 0; i < 10; i++) {
		if (m_isPlayerMoving[i]) {
			Player* pPlayer = (i < 5) ? pGreenTeam[i] : pRedTeam[i - 5];
			if (pPlayer != nullptr) {
				// Vérifier si le joueur est proche de sa destination et arrêter s'il l'a atteinte
				sf::Vector2f currentPosition = pPlayer->GetPosition(0.5f, 0.5f);
				float distance = std::sqrt(
					(m_targetPosition[i].x - currentPosition.x) * (m_targetPosition[i].x - currentPosition.x) +
					(m_targetPosition[i].y - currentPosition.y) * (m_targetPosition[i].y - currentPosition.y)
				);

				if (distance <= 1.0f) { // Arrêter le mouvement si proche de la destination
					m_isPlayerMoving[i] = false;
					pPlayer->SetPosition(m_targetPosition[i].x, m_targetPosition[i].y);  // Réglez la position finale
				}
				else {
					// Utilisez GoToPosition pour déplacer le joueur progressivement
					pPlayer->GoToPosition(m_targetPosition[i].x, m_targetPosition[i].y, 100.f);
				}
			}
		}
	}

	if (pEntitySelected != nullptr)
	{
		sf::Vector2f position = pEntitySelected->GetPosition(0.f, 0.f);
		float radius = pEntitySelected->GetRadius();
		float space = 10;
		//Debug::DrawRectangle(position.x - space, position.y - space, radius * 2 + space * 2, radius * 2 + space * 2, sf::Color::Green);
	}

	for (int i = 0; i < 3; i++)
	{
		const AABB& aabb = mAreas[i];

		//Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax - aabb.xMin, aabb.yMax - aabb.yMin, sf::Color::Yellow);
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
void GameScene::MovePlayerToPosition(Player* pPlayer, int x, int y, float speed)
{
	// Obtenez la position actuelle du joueur
	sf::Vector2f currentPos = pPlayer->GetPosition(0.5f, 0.5f); // Position actuelle
	sf::Vector2f direction(x - currentPos.x, y - currentPos.y); // Direction vers la cible

	float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y); // Calcul de la distance totale
	if (distance == 0) return; // Si déjà à la destination

	// Normalisez la direction
	direction /= distance;

	// Vitesse de déplacement par étape (en fonction du frame rate)
	float stepSize = speed * 0.016f; // 16 ms pour un mouvement plus fluide (60 FPS)

	// Déplacer progressivement jusqu'à la destination ou jusqu'à ce que la position soit invalide
	while (distance > stepSize)
	{
		// Calculer la nouvelle position après un petit pas
		sf::Vector2f newPosition = currentPos + direction * stepSize;

		// Vérifier si cette nouvelle position est valide
		if (IsPositionAvailableForPlayer(pPlayer, newPosition.x, newPosition.y))
		{
			// Si aucune collision, mettre à jour la position
			pPlayer->SetPosition(newPosition.x, newPosition.y);
			currentPos = newPosition; // Mettre à jour la position actuelle
			distance -= stepSize; // Réduire la distance restante
		}
		else
		{
			// Si une collision est détectée, arrêter le mouvement avant la collision
			break;
		}
	}

	// Finalement, assurez-vous que le joueur se trouve exactement à la destination si possible
	if (distance <= stepSize)
	{
		pPlayer->SetPosition(x, y);
	}
}

void GameScene::OnEvent(const sf::Event& event)
{
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Left) {
		for (size_t i = 0; i < sizeof(pGreenTeam) / sizeof(pGreenTeam)[0]; i++) {
			TrySetSelectedEntity(pGreenTeam[i], event.mouseButton.x, event.mouseButton.y);
			TrySetSelectedEntity(pRedTeam[i], event.mouseButton.x, event.mouseButton.y);
		}
	}

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{
		if (pEntitySelected != nullptr)
		{
			// Définir la position cible pour le joueur sélectionné
			sf::Vector2f targetPos(event.mouseButton.x, event.mouseButton.y);
			if (IsPositionAvailableForPlayer(pEntitySelected, targetPos.x, targetPos.y))
			{
				// Trouver l'index du joueur sélectionné (vert ou rouge)
				int index = -1;
				for (int i = 0; i < 5; i++) {
					if (pGreenTeam[i] == pEntitySelected) {
						index = i;
						break;
					}
					if (pRedTeam[i] == pEntitySelected) {
						index = i + 5;
						break;
					}
				}

				if (index != -1) {
					m_targetPosition[index] = targetPos;  // Enregistrer la destination
					m_isPlayerMoving[index] = true;        // Commencer à déplacer le joueur
				}
			}
		}
	}

	if (event.mouseButton.button == sf::Mouse::Button::Middle) {
		for (size_t i = 0; i < sizeof(pGreenTeam) / sizeof(pGreenTeam)[0]; i++) {
			ThrowBall(pGreenTeam[i], event.mouseButton.x, event.mouseButton.y);
			ThrowBall(pRedTeam[i], event.mouseButton.x, event.mouseButton.y);
		}
	}
}
