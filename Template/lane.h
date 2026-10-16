
#pragma once

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;
constexpr int LANES = 3;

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
