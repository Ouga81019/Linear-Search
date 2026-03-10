#pragma once

#include <vector>
#include "Node.h"

enum Mode
{
    DFS_MODE,
    BFS_MODE,
    DIJKSTRA_MODE,
    ASTAR_MODE
};

extern bool visited[21][21];
extern bool goalReached;

extern Node startPos;
extern Node goalPos;

void InitSearch();
void StepSearch(Mode mode);