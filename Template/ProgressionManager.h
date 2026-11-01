#ifndef PROGRESSION_MANAGER_H
#define PROGRESSION_MANAGER_H

#include <iostream>

// --- Task 4.1: Progression & Game States ---
enum class GameState {
    MAIN_MENU,
    CUTSCENE,
    PLAYING,
    PAUSED,
    LOST,
    WIN
};

// --- Task 4.7: Card Selection & UI Data ---
enum class SelectedCard { NONE, MELEE, RANGED, DEFENSE };

struct PlayerCardUI {
    SelectedCard type;
    float xLeft, xRight, yBottom, yTop;
    int cost;
};

class ProgressionManager {
public:
    // --- Economy Constants (Tasks 4.2 - 4.6) ---
    static const int MELEE_COST = 10;                           // Task 4.3
    static const int RANGED_UNLOCK_THRESHOLD = MELEE_COST * 2;  // Task 4.4 (20 coins)
    static const int DEFENSE_UNLOCK_THRESHOLD = MELEE_COST * 3; // Task 4.5 (30 coins)
    static const int STARTING_COINS = MELEE_COST * 3;           // Task 4.2 & 4.6 (30 coins)

    // --- State Variables ---
    GameState currentState;
    int currentCoins;
    SelectedCard currentSelectedCard;
    bool rangedUnlocked;
    bool defenseUnlocked;

    // --- Player Card UI Layout ---
    PlayerCardUI cards[3];

    ProgressionManager() {
        currentState = GameState::MAIN_MENU; // Task 4.1
        currentCoins = STARTING_COINS;      // Task 4.2 & 4.6
        currentSelectedCard = SelectedCard::NONE;
        rangedUnlocked = false;
        defenseUnlocked = false;

        // Set card positions (NDC Space top-left)
        cards[0] = { SelectedCard::MELEE,   -0.95f, -0.75f, 0.83f, 0.95f, MELEE_COST };
        cards[1] = { SelectedCard::RANGED,  -0.70f, -0.50f, 0.83f, 0.95f, RANGED_UNLOCK_THRESHOLD };
        cards[2] = { SelectedCard::DEFENSE, -0.45f, -0.25f, 0.83f, 0.95f, DEFENSE_UNLOCK_THRESHOLD };
    }

    void resetForNewGame() {
        currentState = GameState::PLAYING;
        currentCoins = STARTING_COINS;
        currentSelectedCard = SelectedCard::NONE;
        rangedUnlocked = false;
        defenseUnlocked = false;
    }

    void finishGame(GameState result) {
        if (currentState == GameState::PLAYING &&
            (result == GameState::LOST || result == GameState::WIN))
            currentState = result;
    }

    void updatePlayerAvailability() {
        rangedUnlocked = currentCoins >= RANGED_UNLOCK_THRESHOLD;
        defenseUnlocked = currentCoins >= DEFENSE_UNLOCK_THRESHOLD;
    }

    void addCoins(int amount) {
        if (amount <= 0)
            return;

        currentCoins += amount;
        updatePlayerAvailability();
    }

    // --- Tasks 4.11 & 4.12: Dynamic Lock Checks ---
    bool isCardUnlocked(SelectedCard card) const {
        if (card == SelectedCard::MELEE)   return currentCoins >= MELEE_COST;
        if (card == SelectedCard::RANGED)  return rangedUnlocked;
        if (card == SelectedCard::DEFENSE) return defenseUnlocked;
        return false;
    }

    // --- Tasks 4.8 - 4.10: Purchase & Placement Validation ---
    bool tryPlacePlayer(SelectedCard cardType, int laneIndex) {
        if (cardType == SelectedCard::NONE || laneIndex < 0 || laneIndex >= 3) return false;

        int cost = 0;

        // Evaluate lock status and required cost
        if (cardType == SelectedCard::MELEE) {
            cost = MELEE_COST;
        }
        else if (cardType == SelectedCard::RANGED && isCardUnlocked(SelectedCard::RANGED)) {
            cost = RANGED_UNLOCK_THRESHOLD;
        }
        else if (cardType == SelectedCard::DEFENSE && isCardUnlocked(SelectedCard::DEFENSE)) {
            cost = DEFENSE_UNLOCK_THRESHOLD;
        }
        else {
            std::cout << "[REJECTED] Card is currently locked!\n"; // Task 4.9
            return false;
        }

        // Task 4.8 & 4.9: Balance check
        if (currentCoins < cost) {
            std::cout << "[REJECTED] Not enough coins! (Required: " << cost
                << ", Balance: " << currentCoins << ")\n"; // Task 4.9
            return false;
        }

        // Task 4.10: Deduct coins
        currentCoins -= cost;
        updatePlayerAvailability();
        std::cout << "[SUCCESS] Purchased troop on Lane " << laneIndex + 1
            << " | Remaining Balance: " << currentCoins << "\n";

        return true;
    }
};

#endif
