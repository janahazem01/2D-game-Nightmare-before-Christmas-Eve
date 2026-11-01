#pragma once

constexpr int WIDTH = 800;   
constexpr int HEIGHT = 600;
constexpr int LANES = 3;

constexpr float HOME_BASE_EDGE_X = -0.86f;
constexpr float ENEMY_ENTRY_X = 0.84f;

constexpr float LANE_HEIGHT = 0.50f;
constexpr float FIRST_LANE_TOP = 0.75f;   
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