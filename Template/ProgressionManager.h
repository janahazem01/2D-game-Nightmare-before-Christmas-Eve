#pragma once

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
    static const int MELEE_COST = 10;
    static const int RANGED_UNLOCK_THRESHOLD = MELEE_COST * 2;
    static const int DEFENSE_UNLOCK_THRESHOLD = MELEE_COST * 3;
    static const int STARTING_COINS = MELEE_COST * 3;

    GameState currentState;
    int currentCoins;
    SelectedCard currentSelectedCard;
    bool rangedUnlocked;
    bool defenseUnlocked;
    PlayerCardUI cards[3];

    ProgressionManager();

    void resetForNewGame();
    void finishGame(GameState result);
    void updatePlayerAvailability();
    void addCoins(int amount);
    bool isCardUnlocked(SelectedCard card) const;
    bool tryPlacePlayer(SelectedCard cardType, int laneIndex);
};
