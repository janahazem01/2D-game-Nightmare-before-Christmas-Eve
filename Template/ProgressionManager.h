
#pragma once

enum class GameState {
    MAIN_MENU,
    CUTSCENE,
    PLAYING,
    PAUSED,
    LOST,
    WIN
};

enum class SelectedCard { NONE, MELEE, RANGED, DEFENSE };

struct PlayerCardUI {
    SelectedCard type;
    float xLeft, xRight, yBottom, yTop;
    int cost;
};

class ProgressionManager {
public:
    static const int MELEE_COST = 10;
    static const int RANGED_UNLOCK_THRESHOLD = MELEE_COST * 2;
    static const int DEFENSE_UNLOCK_THRESHOLD = MELEE_COST * 3;
    static const int STARTING_COINS = 40;

    GameState currentState;
    int currentCoins;
    SelectedCard currentSelectedCard;
    bool rangedUnlocked;
    bool defenseUnlocked;
    int meleePlayersPurchased;
    PlayerCardUI cards[3];

    ProgressionManager();

    void resetForNewGame();
    void finishGame(GameState result);
    void updatePlayerAvailability();
    void addCoins(int amount);
    bool isCardUnlocked(SelectedCard card) const;
    bool tryPlacePlayer(SelectedCard cardType, int laneIndex);
};
