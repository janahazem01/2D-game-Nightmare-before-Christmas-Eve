#include "lane.h"

Lane lanes[LANES] = {
    {1, HOME_BASE_EDGE_X, ENEMY_ENTRY_X, FIRST_LANE_TOP - 1 * LANE_HEIGHT, FIRST_LANE_TOP - 0 * LANE_HEIGHT, false},
    {2, HOME_BASE_EDGE_X, ENEMY_ENTRY_X, FIRST_LANE_TOP - 2 * LANE_HEIGHT, FIRST_LANE_TOP - 1 * LANE_HEIGHT, false},
    {3, HOME_BASE_EDGE_X, ENEMY_ENTRY_X, FIRST_LANE_TOP - 3 * LANE_HEIGHT, FIRST_LANE_TOP - 2 * LANE_HEIGHT, false}
};

float laneY(int lane)
{
    if (lane < 0 || lane >= LANES)
        return 0.0f;
    return (lanes[lane].yBottom + lanes[lane].yTop) / 2.0f;
}
// yBottom <= y < yTop means a point on a shared border belongs to exactly one lane.
int laneAtPoint(float x, float y)
{
    for (int i = 0; i < LANES; ++i)
    {
        if (x >= lanes[i].xStart && x <= lanes[i].xEnd &&
            y >= lanes[i].yBottom && y < lanes[i].yTop)
            return i;
    }
    return -1;
}