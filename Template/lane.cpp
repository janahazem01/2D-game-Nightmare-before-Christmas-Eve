#include "lane.h"

Lane lanes[LANES] = {
    {1, homeBaseEdgeX, enemyEntryX, 0.25f, 0.75f, false},
    {2, homeBaseEdgeX, enemyEntryX, -0.25f, 0.25, false},
    {3, homeBaseEdgeX, enemyEntryX, -0.75, -0.25 , false}
};

float laneY(int lane) {
    if (lane < 0 || lane >= LANES)
        return 0.0f; //invalid lane
    return (lanes[lane].yBottom + lanes[lane].yTop) / 2.0f;
}
//a point is in a lane if it is within the x and y bounds of that lane
int laneAtPoint(float x, float y) {
    for (int i = 0; i < LANES; i++) {
        if (x >= lanes[i].xStart && x <= lanes[i].xEnd && y >= lanes[i].yBottom && y < lanes[i].yTop)
            return i;
    }
    return -1; //not in any lane
}
