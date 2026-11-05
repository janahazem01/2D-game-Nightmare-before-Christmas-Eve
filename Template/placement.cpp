#include "placement.h"
#include "lane.h"
#include "player.h"
#include <iostream>


//called when the player clicks an unlocked card
int placePlayersInSelectedLanes(ProgressionManager& progression, SelectedCard card){
    //the card type and the player type are two different enums so convert one into the other
    PlayerType type;
    if (card == SelectedCard::MELEE)
        type = PlayerType::Melee;
    else if (card == SelectedCard::RANGED)
        type = PlayerType::Ranged;
    else if (card == SelectedCard::DEFENSE)
        type = PlayerType::Defense;
    else
        return 0; //no card selectef

    //a lane must be selected before we place anything
    bool anyLaneSelected = false;
    for (int i = 0; i < LANES; i++){
        if (lanes[i].isSelected)
            anyLaneSelected = true;
    }
    if (!anyLaneSelected){
        std::cout << "Select a lane first.\n";
        return 0;
    }
    int placed = 0;
    for (int i = 0; i < LANES; i++) {
        //never place in a lane that was not selected
        if (!lanes[i].isSelected)
            continue;
        // tryPlacePlayer checks the coins if it fails we stop.
        if (!progression.tryPlacePlayer(card, i))
            break;
        spawnPlayer(type, i);
        placed++;
    }
    return placed;
}

//players & enemies must stay in the lane they spawned in 
//every frame we put their y back to the mddle of their own lane
void enforceLaneLocks(std::vector<Enemy>& enemies){
    for (int i = 0; i < (int)players.size(); i++){
        if (players[i].lane >= 0 && players[i].lane < LANES)
            players[i].position.y = laneY(players[i].lane);
    }
    for (int i = 0; i < (int)enemies.size(); i++){
        if (enemies[i].lane >= 0 && enemies[i].lane < LANES)
            enemies[i].position.y = laneY(enemies[i].lane);
    }
}