#pragma once
#include <vector>
#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>

class Engine;

class Connect4
{
public:
    enum Cell
    {
        EMPTY=0xFFFFFFFF,
        RED=0xFF0000FF,
        YELLOW=0xFF00FFFF,
    };

    Connect4();
    
    // Play a piece in the specified column (0-6)
    // Returns true if successful, false if column is full
    bool play(int col);
    
    // Check if there's a winner
    // Returns RED, YELLOW, or EMPTY (no winner yet)
    Cell checkWinner() const;
    
    // Check if the board is full (tie game)
    bool isFull() const;
    
    // Get the current player
    Cell getCurrentPlayer() const;
    
    // Get a cell value at row, col
    Cell getCell(int row, int col) const;
    
    // Reset the game
    void reset();
    
    // Get board dimensions
    int getRows() const { return rows; }
    int getCols() const { return cols; }

    void draw(Engine& engine, int col);
    
private:
    static const int rows = 6;
    static const int cols = 7;
    std::vector<std::vector<Cell>> board;
    Cell currentPlayer;
    
    // Helper function to check if there's a winner at a specific position
    bool checkWinAt(int row, int col, Cell player) const;
};


