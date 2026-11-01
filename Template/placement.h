#pragma once
#include <vector>
#include "ProgressionManager.h"
#include "Enemy.h"

//places one player of the given card type in EVERY selected lane
//eeturns how many were placed 0 if no lane is selected or coins ran out
int placePlayersInSelectedLanes(ProgressionManager& progression, SelectedCard card);
void enforceLaneLocks(std::vector<Enemy>& enemies); //players and enemies can never leave the lane they spawned in.