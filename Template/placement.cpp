#include "placement.h"
#include "lane.h"
#include "player.h"
#include <iostream>

//convert the purchase systems card type into the player systems type
static bool toPlayerType(SelectedCard card, PlayerType& out){
    switch (card){
    case SelectedCard::MELEE:   out = PlayerType::Melee;   return true;
    case SelectedCard::RANGED:  out = PlayerType::Ranged;  return true;
    case SelectedCard::DEFENSE: out = PlayerType::Defense; return true;
    default:                    return false;
    }
}

int placePlayersInSelectedLanes(ProgressionManager& progression, SelectedCard card){
    PlayerType type;
    if (!toPlayerType(card, type))
        return 0;
	//ensure a lane is selected before trying to place any player
    bool anySelected = false;
    for (int i = 0; i < LANES; ++i)
        if (lanes[i].isSelected)
            anySelected = true;
    if (!anySelected){
        std::cout << "[PLACEMENT] Select a lane first.\n";
        return 0;
    }

    int placed = 0;
    for (int i = 0; i < LANES; ++i){
        if (!lanes[i].isSelected)
            continue;                                   
        if (!progression.tryPlacePlayer(card, i))
            break;
        spawnPlayer(type, i);
        ++placed;
    }
    return placed;
}
void enforceLaneLocks(std::vector<Enemy>& enemies){
    for (Player& p : players)
        if (p.lane >= 0 && p.lane < LANES)
            p.position.y = laneY(p.lane);

    for (Enemy& e : enemies)
        if (e.lane >= 0 && e.lane < LANES)
            e.position.y = laneY(e.lane);
}