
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

    bool hasNegative = (d1 < 0) || (d2 < 0) || (d3 < 0);
    bool hasPositive = (d1 > 0) || (d2 > 0) || (d3 > 0);

    return !(hasNegative && hasPositive);
}

inline bool charactersCollide(glm::vec2 pos1, glm::vec2 pos2)
{
    float halfWidth = 0.12f;
    float halfHeight = 0.12f;

    glm::vec2 bottomLeft(
        pos1.x - halfWidth, pos1.y - halfHeight);

    glm::vec2 bottomRight(
        pos1.x + halfWidth, pos1.y - halfHeight);

    glm::vec2 topRight(
        pos1.x + halfWidth, pos1.y + halfHeight);

    glm::vec2 topLeft(
        pos1.x - halfWidth, pos1.y + halfHeight);

    return pointInTriangle(pos2, bottomLeft, bottomRight, topRight)
        || pointInTriangle(pos2, bottomLeft, topRight, topLeft);
}
