#include "Collectible.h"

#include <algorithm>
#include <cmath>

// All collectible data is owned by this file.
std::vector<Collectible> collectibles;

void spawnCollectible(const glm::vec2& position, int lane, int value)
{
    Collectible collectible{};
    collectible.position = position;
    collectible.lane = lane;
    collectible.value = value;

    collectibles.push_back(collectible);
}

bool playerCollidesWithCollectible(
    const Player& player,
    const Collectible& collectible)
{
    if (player.lane != collectible.lane)
        return false;

    // The player's rendered character spans about 0.10 units horizontally
    // and 0.14 units vertically around its position.
    constexpr float playerHalfWidth = 0.05f;
    constexpr float playerHalfHeight = 0.07f;
    constexpr float collectibleHalfSize = 0.025f;

    float horizontalDistance = std::abs(player.position.x - collectible.position.x);
    float verticalDistance = std::abs((player.position.y + 0.07f) - collectible.position.y);

    return horizontalDistance <= playerHalfWidth + collectibleHalfSize &&
        verticalDistance <= playerHalfHeight + collectibleHalfSize;
}

int collectCollidingCollectibles(const std::vector<Player>& playersInGame)
{
    int collectedValue = 0;

    for (Collectible& collectible : collectibles)
    {
        if (collectible.collected)
            continue;

        for (const Player& player : playersInGame)
        {
            if (playerCollidesWithCollectible(player, collectible))
            {
                collectible.collected = true;
                collectedValue += collectible.value;
                break;
            }
        }
    }

    return collectedValue;
}

void removeCollectedCollectibles()
{
    collectibles.erase(
        std::remove_if(
            collectibles.begin(),
            collectibles.end(),
            [](const Collectible& collectible) {
                return collectible.collected;
            }),
        collectibles.end());
}
