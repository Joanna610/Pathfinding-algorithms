#include <iostream>

#include "../inc/Maze.h"

int main()
{
    Maze maze;

    maze.createMazeDFS();
    maze.draw();

}