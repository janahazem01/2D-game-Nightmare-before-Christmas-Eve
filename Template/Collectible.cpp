#include "Collectible.h"

#include <algorithm>

namespace
{
    // Lab 3 collision method: use the cross-product sign to test a point
    // against a triangle.
    float triSign(glm::vec2 p1, glm::vec2 p2, glm::vec2 p3)
    {
        return (p1.x - p3.x) * (p2.y - p3.y) -
            (p2.x - p3.x) * (p1.y - p3.y);
    }

    bool pointInTriangle(
        glm::vec2 point, glm::vec2 a, glm::vec2 b, glm::vec2 c)
    {
        const float d1 = triSign(point, a, b);
        const float d2 = triSign(point, b, c);
        const float d3 = triSign(point, c, a);

        const bool hasNegative = d1 < 0.0f || d2 < 0.0f || d3 < 0.0f;
        const bool hasPositive = d1 > 0.0f || d2 > 0.0f || d3 > 0.0f;

        return !(hasNegative && hasPositive);
    }
}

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

    // Keep the current approximate hitbox sizes and include the coin's size
    // by expanding the player's rectangle before splitting it into triangles.
    constexpr float playerHalfWidth = 0.05f;
    constexpr float playerHalfHeight = 0.07f;
    constexpr float collectibleHalfSize = 0.025f;
    constexpr float playerCenterYOffset = 0.07f;

    const glm::vec2 playerCenter(
        player.position.x,
        player.position.y + playerCenterYOffset);
    const float halfWidth = playerHalfWidth + collectibleHalfSize;
    const float halfHeight = playerHalfHeight + collectibleHalfSize;

    const glm::vec2 bottomLeft(
        playerCenter.x - halfWidth, playerCenter.y - halfHeight);
    const glm::vec2 bottomRight(
        playerCenter.x + halfWidth, playerCenter.y - halfHeight);
    const glm::vec2 topRight(
        playerCenter.x + halfWidth, playerCenter.y + halfHeight);
    const glm::vec2 topLeft(
        playerCenter.x - halfWidth, playerCenter.y + halfHeight);

    // Two triangles cover the rectangular hitbox. The coin center is tested
    // against both, matching the Lab 3 point-in-triangle approach.
    return pointInTriangle(collectible.position, bottomLeft, bottomRight, topRight) ||
        pointInTriangle(collectible.position, bottomLeft, topRight, topLeft);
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
