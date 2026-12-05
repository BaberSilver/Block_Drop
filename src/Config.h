#pragma once
#include <array>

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
constexpr float START_FALL_DELAY_SECONDS = 0.5f;
constexpr float MIN_FALL_DELAY_SECONDS = 0.1f;
constexpr float FALL_SPEEDUP_PER_LEVEL = 0.04f;

constexpr int LINES_PER_LEVEL = 10;
constexpr std::array<int, SHAPE_SIZE + 1> POINTS_FOR_LINES = {0, 100, 300, 500, 800};

constexpr float STATS_X = 60.f;
constexpr float STATS_Y = 40.f;
constexpr float STATS_SPACING = 90.f;
constexpr float STATS_VALUE_OFFSET = 28.f;
}
