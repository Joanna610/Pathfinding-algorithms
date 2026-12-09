#include <GLFW/glfw3.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <atomic>

#define size 50
#define CELL_COUNT size * size

class Maze{
    
    int delay = 0;          // Delay in nanoseconds
    float wallThickness = 2.0f; // Wall thickness in pixels

    bool visited[CELL_COUNT] = {0};

    // [0] = left wall
    // [1] = top wall
    // 0 = wall exists
    // 1 = wall removed

    bool walls[CELL_COUNT][2] = {0};


    std::atomic<int> currentCell;
    std::atomic<bool> generationFinished;

    int start = 0;
    int goal = CELL_COUNT - 1;

public:
    int nextCell(int pos);
    void connect(int pos1, int pos2);
    void randomdfs(int cell);
    void createMazeDFS();
    void drawVerticalWall(float x, float y1, float y2, float thickness);
    void drawHorizontalWall(float x1, float x2, float y, float thickness);
    int draw();
};