
#pragma once
#include <glm/glm.hpp>

inline float triSign(glm::vec2 p1, glm::vec2 p2, glm::vec2 p3)
{
    return (p1.x - p3.x) * (p2.y - p3.y)
        - (p2.x - p3.x) * (p1.y - p3.y);
}

inline bool pointInTriangle(glm::vec2 pt,
    glm::vec2 a, glm::vec2 b, glm::vec2 c)
{
    float d1 = triSign(pt, a, b);
    float d2 = triSign(pt, b, c);
    float d3 = triSign(pt, c, a);

    bool hasNeg = (d1 < 0) || (d2 < 0) || (d3 < 0);
    bool hasPos = (d1 > 0) || (d2 > 0) || (d3 > 0);

    return !(hasNeg && hasPos);
}

// Shared collision check for BOTH sides.
inline bool charactersCollide(glm::vec2 playerPos,
    glm::vec2 enemyPos)
{
    const float width = 0.12f;
    const float height = 0.12f;

    // Triangle centered around the player.
    glm::vec2 a(playerPos.x - width, playerPos.y - height);
    glm::vec2 b(playerPos.x + width, playerPos.y - height);
    glm::vec2 c(playerPos.x, playerPos.y + height);

    // Triangle centered around the enemy.
    glm::vec2 d(enemyPos.x - width, enemyPos.y - height);
    glm::vec2 e(enemyPos.x + width, enemyPos.y - height);
    glm::vec2 f(enemyPos.x, enemyPos.y + height);

    return pointInTriangle(enemyPos, a, b, c)
        || pointInTriangle(playerPos, d, e, f);
}
#pragma once
