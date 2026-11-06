
#include "lane.h"

Lane lanes[LANES] = {
    {1, homeBaseEdgeX, enemyEntryX, 0.05f, 0.55f, false},
    {2, homeBaseEdgeX, enemyEntryX, -0.45f, 0.05f, false},
    {3, homeBaseEdgeX, enemyEntryX, -0.95f, -0.45f, false}
};
float laneY(int lane) {
    return (lanes[lane].yBottom + lanes[lane].yTop) / 2.0f;
}

int laneAtPoint(float x, float y) {
    for (int i = 0; i < LANES; i++) {
        if (x >= lanes[i].xStart && x <= lanes[i].xEnd && y >= lanes[i].yBottom && y < lanes[i].yTop)
            return i;
    }
    return -1; 
}
