#pragma once

//window size
const int WIDTH = 800;
const int HEIGHT = 600;

const int LANES = 3;
//left and right edges of the lanes in ndc 
const float homeBaseEdgeX = -0.86f;
const float enemyEntryX = 0.84f;

struct Lane {
    int id;
    float xStart;
    float xEnd;
    float yBottom;
    float yTop;
    bool isSelected;
};

extern Lane lanes[LANES]; 

float laneY(int lane); //center y of a lane
int   laneAtPoint(float x, float y); //which lane contains this point 