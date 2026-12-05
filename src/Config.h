#pragma once

namespace config {

constexpr int ROWS = 20;
constexpr int COLS = 10;

constexpr int PIECE_TYPES = 7;
constexpr int I_TYPE = 1;
constexpr int O_TYPE = 2;
constexpr int T_TYPE = 3;
constexpr int S_TYPE = 4;
constexpr int Z_TYPE = 5;
constexpr int J_TYPE = 6;
constexpr int L_TYPE = 7;
constexpr int SHAPE_SIZE = 4;
constexpr int SHAPE_CELLS = SHAPE_SIZE * SHAPE_SIZE;

constexpr unsigned WINDOW_WIDTH = 800;
constexpr unsigned WINDOW_HEIGHT = 600;
constexpr unsigned FRAME_RATE = 60;

constexpr float CELL = 28.f;
constexpr float BOARD_X = 260.f;
constexpr float BOARD_Y = 20.f;

constexpr float NEXT_X = 580.f;
constexpr float NEXT_LABEL_Y = 40.f;
constexpr float NEXT_PIECE_Y = 70.f;

constexpr int SPAWN_X = 3;
constexpr int SPAWN_Y = -1;
constexpr float FALL_DELAY_SECONDS = 0.5f;
}
