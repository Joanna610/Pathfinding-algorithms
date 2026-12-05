// AI GENERATED

#include <GLFW/glfw3.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <mutex>
#include <atomic>

using namespace std::this_thread;
using namespace std::chrono;

// ==============================
// MAZE SETTINGS
// ==============================

const int size = 50;
const int CELL_COUNT = size * size;

int delay = 0;          // Delay in nanoseconds
float wallThickness = 2.0f; // Wall thickness in pixels

// ==============================
// MAZE CREATION
// ==============================

bool visited[CELL_COUNT] = {0};

// [0] = left wall
// [1] = top wall
// 0 = wall exists
// 1 = wall removed

bool walls[CELL_COUNT][2] = {0};

std::mutex wallsMutex;

std::atomic<int> currentCell(0);
std::atomic<bool> generationFinished(false);

// ==============================
// MAZE SOLVING VARIABLES
// ==============================

int start = 0;
int goal = CELL_COUNT - 1;

// ==============================
// FIND NEXT CELL
// ==============================

int nextCell(int pos, int size)
{
    int optionCount = 0;
    int options[4];

    // UP
    if (pos >= size)
    {
        if (!visited[pos - size])
        {
            options[optionCount++] = -size;
        }
    }

    // RIGHT
    if (pos % size != size - 1)
    {
        if (!visited[pos + 1])
        {
            options[optionCount++] = 1;
        }
    }

    // DOWN
    if (pos < size * (size - 1))
    {
        if (!visited[pos + size])
        {
            options[optionCount++] = size;
        }
    }

    // LEFT
    if (pos % size != 0)
    {
        if (!visited[pos - 1])
        {
            options[optionCount++] = -1;
        }
    }

    // No available neighbors
    if (optionCount == 0)
    {
        return 0;
    }

    // Choose a random direction
    return options[rand() % optionCount];
}

// ==============================
// CONNECT TWO CELLS
// ==============================

void connect(int pos1, int pos2)
{
    std::lock_guard<std::mutex> lock(wallsMutex);

    // RIGHT
    if (pos2 == pos1 + 1)
    {
        walls[pos2][0] = 1;
    }

    // DOWN
    else if (pos2 == pos1 + size)
    {
        walls[pos2][1] = 1;
    }

    // LEFT
    else if (pos1 == pos2 + 1)
    {
        walls[pos1][0] = 1;
    }

    // UP
    else if (pos1 == pos2 + size)
    {
        walls[pos1][1] = 1;
    }
}

// ==============================
// RANDOM DFS
// ==============================

void randomdfs(int cell)
{
    visited[cell] = 1;

    currentCell.store(cell);

    while (true)
    {
        int direction = nextCell(cell, size);

        // No more unvisited neighbors
        if (direction == 0)
        {
            break;
        }

        int next = cell + direction;

        sleep_for(nanoseconds(delay));

        // Remove the wall
        connect(cell, next);

        // Move to the next cell
        cell = next;

        currentCell.store(cell);

        // Recursive DFS
        randomdfs(cell);

        // Backtracking
        currentCell.store(cell);
    }
}

// ==============================
// CREATE MAZE
// ==============================

void createMazeDFS()
{
    for (int i = 0; i < CELL_COUNT; i++)
    {
        visited[i] = 0;
    }

    randomdfs(start);

    generationFinished.store(true);
}

// ==============================
// DRAW WALL AS RECTANGLE
// ==============================

void drawVerticalWall(float x, float y1, float y2, float thickness)
{
    float half = thickness / 2.0f;

    glBegin(GL_QUADS);

    glVertex2f(x - half, y1);
    glVertex2f(x + half, y1);
    glVertex2f(x + half, y2);
    glVertex2f(x - half, y2);

    glEnd();
}

void drawHorizontalWall(float x1, float x2, float y, float thickness)
{
    float half = thickness / 2.0f;

    glBegin(GL_QUADS);

    glVertex2f(x1, y + half);
    glVertex2f(x2, y + half);
    glVertex2f(x2, y - half);
    glVertex2f(x1, y - half);

    glEnd();
}

// ==============================
// DRAW MAZE
// ==============================

int draw()
{
    GLFWwindow* window;

    if (!glfwInit())
    {
        return -1;
    }

    window = glfwCreateWindow(
        1000,
        1000,
        "Maze Generator",
        NULL,
        NULL
    );

    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Enable VSync
    glfwSwapInterval(1);

    // White background
    glClearColor(1, 1, 1, 1);

    float gridSize = (float)size;

    // Wall thickness converted from pixels to OpenGL coordinates
    float thickness = 2.0f * wallThickness / 1000.0f;

    // Local copy of walls (thread-safe)
    bool wallSnapshot[CELL_COUNT][2];

    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        // Copy wall data safely
        {
            std::lock_guard<std::mutex> lock(wallsMutex);

            for (int i = 0; i < CELL_COUNT; i++)
            {
                wallSnapshot[i][0] = walls[i][0];
                wallSnapshot[i][1] = walls[i][1];
            }
        }

        int activeCell = currentCell.load();

        // ==============================
        // DRAW CELLS
        // ==============================

        for (int j = 0; j < size; j++)
        {
            for (int i = 0; i < size; i++)
            {
                int position = i + j * size;

                float x = -1.0f + (2.0f * i) / gridSize;
                float y = 1.0f - (2.0f * j) / gridSize;

                float cellWidth = 2.0f / gridSize;

                // Cell colors
                if (position == activeCell &&
                    !generationFinished.load())
                {
                    glColor3f(0, 1, 0);
                }
                else if (position == start)
                {
                    glColor3f(1, 0, 0);
                }
                else
                {
                    glColor3f(1, 1, 1);
                }

                // Draw cell
                glBegin(GL_QUADS);

                glVertex2f(x, y);
                glVertex2f(x + cellWidth, y);
                glVertex2f(x + cellWidth, y - cellWidth);
                glVertex2f(x, y - cellWidth);

                glEnd();
            }
        }

        // ==============================
        // DRAW WALLS
        // ==============================

        glColor3f(0, 0, 0);

        for (int j = 0; j < size; j++)
        {
            for (int i = 0; i < size; i++)
            {
                int position = i + j * size;

                float x = -1.0f + (2.0f * i) / gridSize;
                float y = 1.0f - (2.0f * j) / gridSize;

                float cellWidth = 2.0f / gridSize;

                // LEFT WALL
                if (wallSnapshot[position][0] == 0)
                {
                    drawVerticalWall(
                        x,
                        y,
                        y - cellWidth,
                        thickness
                    );
                }

                // TOP WALL
                if (wallSnapshot[position][1] == 0)
                {
                    drawHorizontalWall(
                        x,
                        x + cellWidth,
                        y,
                        thickness
                    );
                }
            }
        }

        // ==============================
        // OUTER WALLS
        // ==============================

        // RIGHT BORDER
        drawVerticalWall(
            1.0f,
            1.0f,
            -1.0f,
            thickness
        );

        // BOTTOM BORDER
        drawHorizontalWall(
            -1.0f,
            1.0f,
            -1.0f,
            thickness
        );

        // ==============================
        // UPDATE WINDOW
        // ==============================

        glfwSwapBuffers(window);

        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}

// ==============================
// MAIN
// ==============================

int main()
{
    srand((unsigned int)time(NULL));

    // Generate maze in a separate thread
    std::thread mazeGenerator(createMazeDFS);

    // Draw maze in the main thread
    int result = draw();

    // Wait for generation thread
    mazeGenerator.join();

    return result;
}