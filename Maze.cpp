#include "Maze.h"
#include "Node.h"
#include "Direction.h"

#include <vector>
#include <algorithm>

using namespace std;

const int WALL = 1;
const int ROAD = 0;

int maze[ROWS][COLS];

vector<Node> stackMaze;

void InitMaze()
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            maze[r][c] = WALL;

    stackMaze.clear();

    stackMaze.push_back({ 1,1 });
    maze[1][1] = ROAD;
}

bool MazeGenStep()
{
    if (stackMaze.empty())
        return true;

    Node cur = stackMaze.back();

    vector<int> dirs = { 0,1,2,3 };
    random_shuffle(dirs.begin(), dirs.end());

    for (int d : dirs)
    {
        int nr = cur.r + dr[d] * 2;
        int nc = cur.c + dc[d] * 2;

        if (nr <= 0 || nr >= ROWS - 1 || nc <= 0 || nc >= COLS - 1)
            continue;

        if (maze[nr][nc] == WALL)
        {
            maze[cur.r + dr[d]][cur.c + dc[d]] = ROAD;
            maze[nr][nc] = ROAD;

            stackMaze.push_back({ nr,nc });
            return false;
        }
    }

    stackMaze.pop_back();
    return false;
}