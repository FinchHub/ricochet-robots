#pragma once
#include <SDL2/SDL_ttf.h>
#include <vector>
#include "board.h"

enum Status {
    ONGOING,
    PLAYER_1_WINS,
    PLAYER_2_WINS,
    DRAW
};

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Player {
public:
    int row;
    int col;
    int score;
    char icon;
};

class Game {
private:
    Board board;
    Player player1;
    Player player2;

    Status gameStatus;
    int currentPlayer;
    Direction lastMove;

public:
    Game();
    virtual ~Game() = default;

    Status status() const;
    void display(SDL_Renderer* renderer, TTF_Font* font) const;
    void moveDir(Direction dir) { lastMove = dir; }
    void gameTurn();
};
