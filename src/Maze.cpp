// AI GENERATED

#include "../inc/Maze.h"

int Maze::nextCell(int pos)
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

void Maze::connect(int pos1, int pos2)
{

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

void Maze::randomdfs(int cell)
{
    visited[cell] = 1;

    currentCell.store(cell);

    while (true)
    {
        int direction = nextCell(cell);

        // No more unvisited neighbors
        if (direction == 0)
        {
            break;
        }

        int next = cell + direction;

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

void Maze::createMazeDFS()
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

void Maze::drawVerticalWall(float x, float y1, float y2, float thickness)
{
    float half = thickness / 2.0f;

    glBegin(GL_QUADS);

    glVertex2f(x - half, y1);
    glVertex2f(x + half, y1);
    glVertex2f(x + half, y2);
    glVertex2f(x - half, y2);

    glEnd();
}

void Maze::drawHorizontalWall(float x1, float x2, float y, float thickness)
{
    float half = thickness / 2.0f;

    glBegin(GL_QUADS);

    glVertex2f(x1, y + half);
    glVertex2f(x2, y + half);
    glVertex2f(x2, y - half);
    glVertex2f(x1, y - half);

    glEnd();
}

int Maze::draw()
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