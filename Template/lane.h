
#pragma once

const int WIDTH = 800;
const int HEIGHT = 600;

const int LANES = 3;

const float homeBaseEdgeX = -0.70f;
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

float laneY(int lane); 
int laneAtPoint(float x, float y); 
