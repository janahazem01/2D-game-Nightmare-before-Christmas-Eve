#include "placement.h"
#include "lane.h"
#include "player.h"
#include <iostream>

static bool defensePending = false;
static int defenseLane = -1;

static bool toPlayerType(SelectedCard card, PlayerType& out) {
    switch (card) {
    case SelectedCard::MELEE: out = PlayerType::Melee; return true;
    case SelectedCard::RANGED: out = PlayerType::Ranged; return true;
    case SelectedCard::DEFENSE: out = PlayerType::Defense; return true;
    default: return false;
    }
}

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

int placePlayersInSelectedLanes(ProgressionManager& progression, SelectedCard card) {
    PlayerType type;
    if (!toPlayerType(card, type)) return 0;
    if (defensePending) return 0; // Finish the previous placement first.

    bool anySelected = false;
    for (int i = 0; i < LANES; ++i)
        if (lanes[i].isSelected) anySelected = true;
    if (!anySelected) {
        std::cout << "[PLACEMENT] Select a lane first.\n";
        return 0;
    }

    // Only Defense gets mouse-position placement.
    // When several lanes are selected, use the first selected lane.
    if (type == PlayerType::Defense) {
        for (int i = 0; i < LANES; ++i) {
            if (!lanes[i].isSelected) continue;
            if (!progression.tryPlacePlayer(card, i)) return 0;
            defensePending = true;
            defenseLane = i;
            std::cout << "[PLACEMENT] Move the mouse inside lane " << i + 1
                << " and click to place Defense.\n";
            return 1;
        }
    }

    // Original Melee/Ranged logic unchanged.
    int placed = 0;
    for (int i = 0; i < LANES; ++i) {
        if (!lanes[i].isSelected) continue;
        if (!progression.tryPlacePlayer(card, i)) break;
        spawnPlayer(type, i);
        ++placed;
    }
    return placed;
}

void enforceLaneLocks(std::vector<Enemy>& enemies) {
    for (Player& p : players)
        if (p.lane >= 0 && p.lane < LANES) {
            p.position.y = laneY(p.lane);
            const float laneStart = lanes[p.lane].xStart + 0.08f;
            if (p.position.x < laneStart)
                p.position.x = laneStart;
        }
    for (Enemy& e : enemies)
        if (e.lane >= 0 && e.lane < LANES)
            e.position.y = laneY(e.lane);
}
