#pragma once
#include <vector>
#include "ProgressionManager.h"
#include "Enemy.h"

int placePlayersInSelectedLanes(ProgressionManager& progression, SelectedCard card);
void enforceLaneLocks(std::vector<Enemy>& enemies);

// Defense placement: purchase first, then click the desired position.
bool isDefensePlacementPending();
int pendingDefenseLane();
void finishDefensePlacement(float mouseX, float mouseY);
void cancelDefensePlacement();
