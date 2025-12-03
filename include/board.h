#pragma once
#include <vector>
#include <iostream>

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

    void print() const;
    BoardElement getCell(int row, int col) const;
    void setCell(int row, int col, BoardElement value);
    void generateBoard();

};
