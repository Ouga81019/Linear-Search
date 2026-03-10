#pragma once

const int ROWS = 21;
const int COLS = 21;

extern int maze[ROWS][COLS];

void InitMaze();
bool MazeGenStep();