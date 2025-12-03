#pragma once
#include <vector>
#include <iostream>
#include <SDL2/SDL.h>

enum BoardElement {
    EMPTY,
    WALL,
    CHIP,
    PLAYER_1,
    PLAYER_2
};

class Board {
private: 
    std::vector<std::vector<BoardElement>> grid;
    int rows;
    int cols;

public:
    Board(int r = 8, int c = 8);
    virtual ~Board() = default;

    void draw(SDL_Renderer* renderer) const;
    BoardElement getCell(int row, int col) const;
    void setCell(int row, int col, BoardElement value);
    void generateBoard();
};
