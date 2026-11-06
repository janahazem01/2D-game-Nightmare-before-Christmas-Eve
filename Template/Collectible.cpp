
#include "Collectible.h"
#include <algorithm>
#include "Collision.h"

std::vector<Collectible> collectibles;

// Spawn a collectible
void spawnCollectible(const glm::vec2 position, int lane, int value)
{
    Collectible collectible{};

    collectible.position = position;
    collectible.lane = lane;
    collectible.value = value;
    collectible.collected = false;

    collectibles.push_back(collectible);
}

// Check collision between a player and a collectible
bool playerCollidesWithCollectible(
    const Player player,
    const Collectible collectible)
{
    // They must be in the same lane
    if (player.lane != collectible.lane)
        return false;

    // Dead players cannot collect items
    if (player.health <= 0 || player.state == PlayerState::Dead)
        return false;

    float x = player.position.x;
    float y = player.position.y;

    glm::vec2 bottomLeft(x - 0.075f, y - 0.025f);
    glm::vec2 bottomRight(x + 0.075f, y - 0.025f);
    glm::vec2 topRight(x + 0.075f, y + 0.165f);
    glm::vec2 topLeft(x - 0.075f, y + 0.165f);

    return pointInTriangle(
        collectible.position,
        bottomLeft,
        bottomRight,
        topRight)
        ||
        pointInTriangle(
            collectible.position,
            bottomLeft,
            topRight,
            topLeft);
}

// Collect items that collide with players
int collectCollidingCollectibles(
    const std::vector<Player> playersInGame)
{
    int collectedValue = 0;

    // Use & to modify the actual collectible
    for (Collectible& collectible : collectibles)
    {
        if (collectible.collected == false)
        {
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
    }

    return collectedValue;
}

// Remove collected items from the vector
void removeCollectedCollectibles()
{
    collectibles.erase(
        std::remove_if(
            collectibles.begin(),
            collectibles.end(),
            [](const Collectible& collectible)
            {
                return collectible.collected;
            }),
        collectibles.end());
}
