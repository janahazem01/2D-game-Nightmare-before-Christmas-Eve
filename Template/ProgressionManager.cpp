
#include "ProgressionManager.h"

#include <iostream>

ProgressionManager::ProgressionManager()
    : currentState(GameState::MAIN_MENU),
    currentCoins(STARTING_COINS),
    currentSelectedCard(SelectedCard::NONE),
    rangedUnlocked(false),
    defenseUnlocked(false),
    meleePlayersPurchased(0)
{
    cards[0] = { SelectedCard::MELEE, -0.95f, -0.75f, 0.83f, 0.95f, MELEE_COST };
    cards[1] = { SelectedCard::RANGED, -0.70f, -0.50f, 0.83f, 0.95f, RANGED_UNLOCK_THRESHOLD };
    cards[2] = { SelectedCard::DEFENSE, -0.45f, -0.25f, 0.83f, 0.95f, DEFENSE_UNLOCK_THRESHOLD };
}

void ProgressionManager::resetForNewGame()
{
    currentState = GameState::PLAYING;
    currentCoins = STARTING_COINS;
    currentSelectedCard = SelectedCard::NONE;
    rangedUnlocked = false;
    defenseUnlocked = false;
    meleePlayersPurchased = 0;
}

void ProgressionManager::finishGame(GameState result)
{
    if (currentState == GameState::PLAYING &&
        (result == GameState::LOST || result == GameState::WIN))
        currentState = result;
}

void ProgressionManager::updatePlayerAvailability()
{
    rangedUnlocked = meleePlayersPurchased >= 3;
    defenseUnlocked = meleePlayersPurchased >= 3;
}

void ProgressionManager::addCoins(int amount)
{
    if (amount <= 0)
        return;

    currentCoins += amount;
    updatePlayerAvailability();
}


bool ProgressionManager::isCardUnlocked(SelectedCard card) const
{
    if (card == SelectedCard::MELEE)
        return currentCoins >= MELEE_COST;

    if (card == SelectedCard::RANGED)
        return rangedUnlocked && currentCoins >= RANGED_UNLOCK_THRESHOLD;

    if (card == SelectedCard::DEFENSE)
        return defenseUnlocked && currentCoins >= DEFENSE_UNLOCK_THRESHOLD;

    return false;
}

bool ProgressionManager::tryPlacePlayer(SelectedCard cardType, int laneIndex)
{
    if (cardType == SelectedCard::NONE || laneIndex < 0 || laneIndex >= 3)
        return false;

    int cost = 0;

    if (cardType == SelectedCard::MELEE)
        cost = MELEE_COST;
    else if (cardType == SelectedCard::RANGED && isCardUnlocked(SelectedCard::RANGED))
        cost = RANGED_UNLOCK_THRESHOLD;
    else if (cardType == SelectedCard::DEFENSE && isCardUnlocked(SelectedCard::DEFENSE))
        cost = DEFENSE_UNLOCK_THRESHOLD;
    else
    {
        std::cout << "[REJECTED] Card is currently locked!\n";
        return false;
    }

    if (currentCoins < cost)
    {
        std::cout << "[REJECTED] Not enough coins! (Required: " << cost
            << ", Balance: " << currentCoins << ")\n";
        return false;
    }

    currentCoins -= cost;

    if (cardType == SelectedCard::MELEE)
        meleePlayersPurchased++;

    updatePlayerAvailability();

    std::cout << "[SUCCESS] Purchased troop on Lane " << laneIndex + 1
        << " | Remaining Balance: " << currentCoins << "\n";

    return true;
}
