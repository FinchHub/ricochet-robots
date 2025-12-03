#include <iostream>
#include <vector>
#include <random>
#include "board.h"

Board::Board(int r, int c) : rows(r), cols(c), grid(r, std::vector<BoardElement>(c, EMPTY)) { }

void Board::print() const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            char gridPiece;
            switch (grid[i][j]) {
                case EMPTY: { gridPiece = '.'; break; }
                case WALL: { gridPiece = '#'; break; }
                case CHIP: { gridPiece = 'C'; break; }
                case PLAYER_1: { gridPiece = 'X'; break; }
                case PLAYER_2: { gridPiece = 'O'; break; }
            }
            std::cout << gridPiece << ' ';
        }
        std::cout << '\n';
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
