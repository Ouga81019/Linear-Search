#include "Search.h"
#include "Maze.h"
#include "Direction.h"

#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>

using namespace std;

bool visited[ROWS][COLS];
bool goalReached = false;

Node startPos{ 1,1 };
Node goalPos{ ROWS - 2, COLS - 2 };

vector<Node> dfsStack;
queue<Node> bfsQueue;

struct ANode
{
    int r, c;
    int g, f;
};

vector<ANode> openA;

int Heuristic(int r, int c)
{
    return abs(goalPos.r - r) + abs(goalPos.c - c);
}

void InitSearch()
{
    memset(visited, 0, sizeof(visited));

    goalReached = false;

    dfsStack.clear();
    bfsQueue = queue<Node>();
    openA.clear();

    dfsStack.push_back(startPos);
    bfsQueue.push(startPos);

    openA.push_back({ startPos.r,startPos.c,0,Heuristic(startPos.r,startPos.c) });
}

void StepDFS()
{
    if (dfsStack.empty() || goalReached) return;

    Node cur = dfsStack.back();
    dfsStack.pop_back();

    if (visited[cur.r][cur.c]) return;

    visited[cur.r][cur.c] = true;

    if (cur.r == goalPos.r && cur.c == goalPos.c)
    {
        goalReached = true;
        return;
    }

    for (int i = 0;i < 4;i++)
    {
        int nr = cur.r + dr[i];
        int nc = cur.c + dc[i];

        if (maze[nr][nc] == 1) continue;
        if (visited[nr][nc]) continue;

        dfsStack.push_back({ nr,nc });
    }
}

void StepBFS()
{
    if (bfsQueue.empty()) return;

    Node cur = bfsQueue.front();
    bfsQueue.pop();

    if (visited[cur.r][cur.c]) return;

    visited[cur.r][cur.c] = true;

    if (cur.r == goalPos.r && cur.c == goalPos.c)
    {
        goalReached = true;
        return;
    }

    for (int i = 0; i < 4; i++)
    {
        int nr = cur.r + dr[i];
        int nc = cur.c + dc[i];

        if (maze[nr][nc] == 1) continue;
        if (visited[nr][nc]) continue;

        bfsQueue.push({ nr,nc });
    }
}

void StepDijkstra()
{
    StepBFS();
}

void StepAStar()
{
    if (openA.empty()) return;

    sort(openA.begin(), openA.end(),
        [](ANode a, ANode b)
        {
            return a.f < b.f;
        });

    ANode cur = openA[0];
    openA.erase(openA.begin());

    if (visited[cur.r][cur.c]) return;

    visited[cur.r][cur.c] = true;

    if (cur.r == goalPos.r && cur.c == goalPos.c)
    {
        goalReached = true;
        return;
    }

    for (int i = 0; i < 4; i++)
    {
        int nr = cur.r + dr[i];
        int nc = cur.c + dc[i];

        if (maze[nr][nc] == 1) continue;
        if (visited[nr][nc]) continue;

        int g = cur.g + 1;
        int f = g + Heuristic(nr, nc);

        openA.push_back({ nr,nc,g,f });
    }
}

void StepSearch(Mode mode)
{
    if (mode == DFS_MODE) StepDFS();
    if (mode == BFS_MODE) StepBFS();
    if (mode == DIJKSTRA_MODE) StepDijkstra();
    if (mode == ASTAR_MODE) StepAStar();
}