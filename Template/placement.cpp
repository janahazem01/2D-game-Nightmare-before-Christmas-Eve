#include "placement.h"
#include "lane.h"
#include "player.h"
#include <iostream>


bool defensePending = false;
int defenseLane = -1; 

bool isDefensePlacementPending() { return defensePending; }
int pendingDefenseLane() { return defenseLane; }
void cancelDefensePlacement() { defensePending = false; defenseLane = -1; }
void finishDefensePlacement(float mouseX, float mouseY) {
    if (!defensePending || defenseLane < 0 || defenseLane >= LANES) return;
    const Lane& lane = lanes[defenseLane];
    if (mouseX < lane.xStart || mouseX > lane.xEnd ||
        mouseY < lane.yBottom || mouseY >= lane.yTop) return;

    // The purchase was already charged. Do not charge again.
    spawnPlayer(PlayerType::Defense, defenseLane);
    players.back().position.x = mouseX;
    players.back().position.y = laneY(defenseLane);
    cancelDefensePlacement();
}

//called when player selects an unlocked card
//only when one lane is selected and has enough coind
int placePlayersInSelectedLanes(ProgressionManager& progression, SelectedCard card)
{
    //card type and player type are two different enums so convert one into the other
    PlayerType type;
    if (card == SelectedCard::MELEE)
        type = PlayerType::Melee;
    else if (card == SelectedCard::RANGED)
        type = PlayerType::Ranged;
    else if (card == SelectedCard::DEFENSE)
        type = PlayerType::Defense;
    else
        return 0; //no card selected

    //finish the previous defense placement first
    if (defensePending)
        return 0;

    //count the selected lanes and remember which one it is
    int selectedCount = 0;
    int chosenLane = -1;
    for (int i = 0; i < LANES; i++){
        if (lanes[i].isSelected){
            selectedCount++;
            chosenLane = i;
        }
    }
    if (selectedCount == 0){
        std::cout << "Select a lane first.\n";
        return 0;
    }
    if (selectedCount > 1){
        std::cout << "Select only one lane to place a player.\n";
        return 0;
    }
    // tryPlacePlayer checks the coins and takes them away
    if (!progression.tryPlacePlayer(card, chosenLane))
        return 0;

    if (type == PlayerType::Defense){
        // wait for a click inside the lane to choose where it stands
        defensePending = true;
        defenseLane = chosenLane;
        std::cout << "Click inside lane " << chosenLane + 1 << " to place the defense.\n";
    }
    else {
        spawnPlayer(type, chosenLane);
    }
    return 1;
}

void enforceLaneLocks(std::vector<Enemy>& enemies){
    for (int i = 0; i < (int)players.size(); i++){
        if (players[i].lane >= 0 && players[i].lane < LANES){
            players[i].position.y = laneY(players[i].lane);

            //player never starts before the left end of its lane
            float laneStart = lanes[players[i].lane].xStart + 0.08f;
            if (players[i].position.x < laneStart)
                players[i].position.x = laneStart;
        }
    }
    for (int i = 0; i < (int)enemies.size(); i++){
        if (enemies[i].lane >= 0 && enemies[i].lane < LANES)
            enemies[i].position.y = laneY(enemies[i].lane);
    }
}