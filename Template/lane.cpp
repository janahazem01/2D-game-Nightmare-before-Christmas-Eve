
#include "lane.h"

Lane lanes[LANES] = {
    {1, -0.84f, 0.82f,  0.25f,  0.75f, false},
    {2, -0.84f, 0.82f, -0.20f,  0.20f, false},
    {3, -0.84f, 0.82f, -0.75f, -0.25f, false}
};

float laneY(int lane)
{
    if (lane < 0 || lane >= LANES)
        return 0.0f;

    return (lanes[lane].yBottom + lanes[lane].yTop) / 2.0f;
}
