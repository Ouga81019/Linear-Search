#include "DxLib.h"

#include "Maze.h"
#include "Search.h"

#pragma comment(lib,"DxLib.lib")
#pragma comment(lib,"winmm.lib")
#pragma comment(lib,"dxguid.lib")
#pragma comment(lib,"comctl32.lib")

const int CELL = 32;

int offsetX = 100;
int offsetY = 50;

Mode mode = DFS_MODE;

void DrawMaze()
{
    for (int r = 0;r < ROWS;r++)
    {
        for (int c = 0;c < COLS;c++)
        {
            int x = offsetX + c * CELL;
            int y = offsetY + r * CELL;

            int color;

            if (maze[r][c] == 1)
                color = GetColor(150, 50, 50);
            else
                color = GetColor(240, 240, 240);

            DrawBox(x, y, x + CELL, y + CELL, color, TRUE);

            if (visited[r][c])
                DrawBox(x, y, x + CELL, y + CELL, GetColor(120, 200, 255), TRUE);

            // スタート
            if (r == startPos.r && c == startPos.c)
                DrawBox(x, y, x + CELL, y + CELL, GetColor(0, 200, 0), TRUE);

            // ゴール
            if (r == goalPos.r && c == goalPos.c)
                DrawBox(x, y, x + CELL, y + CELL, GetColor(255, 0, 0), TRUE);

            DrawBox(x, y, x + CELL, y + CELL, GetColor(0, 0, 0), FALSE);
        }
    }
}
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    ChangeWindowMode(TRUE);
    SetGraphMode(1000, 800, 32);

    DxLib_Init();

    SetDrawScreen(DX_SCREEN_BACK);

    InitMaze();

    bool generating = true;

    while (ProcessMessage() == 0)
    {
        ClearDrawScreen();

        if (generating)
        {
            if (MazeGenStep())
            {
                generating = false;
                InitSearch();
            }
        }
        else
        {
            StepSearch(mode);
        }

        if (CheckHitKey(KEY_INPUT_1)) mode = DFS_MODE;
        if (CheckHitKey(KEY_INPUT_2)) mode = BFS_MODE;
        if (CheckHitKey(KEY_INPUT_3)) mode = DIJKSTRA_MODE;
        if (CheckHitKey(KEY_INPUT_4)) mode = ASTAR_MODE;

        if (CheckHitKey(KEY_INPUT_R))
        {
            generating = true;
            InitMaze();
        }

        DrawMaze();

        DrawFormatString(20, 20, GetColor(255, 255, 255),
            "1:DFS 2:BFS 3:Dijkstra 4:A*  R:Reset");

        ScreenFlip();
    }

    DxLib_End();

    return 0;
}