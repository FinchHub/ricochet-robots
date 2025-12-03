#include <iostream>
#include <vector>
#include <random>
#include "board.h"
#include <SDL2/SDL.h>

Board::Board(int r, int c) : rows(r), cols(c), grid(r, std::vector<BoardElement>(c, EMPTY)) { }

void Board::draw(SDL_Renderer* renderer) const {
    const int cellSize = 62;
    const int boardOffset = 152;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            SDL_Rect cellRect = { boardOffset + j * cellSize, i * cellSize, cellSize, cellSize };

            switch (grid[i][j]) {
                case EMPTY: { SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255); break; }
                case WALL: { SDL_SetRenderDrawColor(renderer, 90, 90, 90, 50); break; }
                case CHIP: { SDL_SetRenderDrawColor(renderer, 250, 250, 0, 1); break; }
                case PLAYER_1: { SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); break; }
                case PLAYER_2: { SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); break; }
            }

            SDL_RenderFillRect(renderer, &cellRect);

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderDrawRect(renderer, &cellRect);

        }
    }
}

BoardElement Board::getCell(int row, int col) const {
    return grid[row][col];
}

void Board::setCell(int row, int col, BoardElement value) {
   grid[row][col] = value; 
}

void Board::generateBoard() {
    std::random_device seeder;
    std::mt19937 engine(seeder());
    std::uniform_int_distribution<int> dist(1, 2);

    //These maps suck. Would like to modify them a little bit if I can remember to later.
    std::vector<std::vector<std::pair<int,int>>> wallPresets = {
        {{0,2},{0,6},{1,2},{1,5},{2,4},{3,0},{3,3},{3,4},{4,2},{4,3},{4,4},{4,6},{5,1},{5,5},{7,4}},
        {{1,1},{1,5},{2,0},{2,3},{2,7},{3,2},{3,3},{4,1},{4,5},{4,6},{5,3},{6,6},{7,0}}
    };
    std::vector<std::vector<std::pair<int,int>>> chipPresets = {
        {{6,2},{6,5},{2,7},{4,0}},
        {{6,1},{6,4},{1,6},{4,2}}
    };

    int randSel = dist(engine) - 1;

    for (auto &row : grid)
        std::fill(row.begin(), row.end(), EMPTY);

    for (auto &w : wallPresets[randSel])
        grid[w.first][w.second] = WALL;

    for (auto &c : chipPresets[randSel])
        grid[c.first][c.second] = CHIP;
}
