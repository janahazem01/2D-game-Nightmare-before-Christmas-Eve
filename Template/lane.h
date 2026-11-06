#pragma once

const int WIDTH = 800;   
const int HEIGHT = 600;
const int LANES = 3;

const float HOME_BASE_EDGE_X = -0.40f;
const float ENEMY_ENTRY_X = 0.84f;
const float LANE_HEIGHT = 0.50f;
const float FIRST_LANE_TOP = 0.55f;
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
int   laneAtPoint(float x, float y); 
