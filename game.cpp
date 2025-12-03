#include <iostream>
#include <limits>
#include <vector>
#include <random>
#include "game.h"
#include "board.h"

Game::Game()
    : board(8,8),
      player1{0,0,0,'X'},
      player2{0,0,0,'O'},
      gameStatus(ONGOING),
      currentPlayer(1)
{
    board.generateBoard(); 

    std::random_device seeder;
    std::mt19937 engine(seeder());
    std::uniform_int_distribution<int> dist(0, 7);

    do {
        player1.row = dist(engine);
        player1.col = dist(engine);
    } while (board.getCell(player1.row, player1.col) != EMPTY);
    board.setCell(player1.row, player1.col, PLAYER_1);
    
    do {
        player2.row = dist(engine);
        player2.col = dist(engine);
    } while (board.getCell(player2.row, player2.col) != EMPTY);
    board.setCell(player2.row, player2.col, PLAYER_2);
}

void Game::display() const {
    board.print();
    std::cout << "(X) Player 1 score: " << player1.score 
              << "     (O) Player 2 score: " << player2.score << "\n";
}

Status Game::status() const {
    int totalChips = player1.score + player2.score;

    if (totalChips >= 4) {
        if (player1.score > player2.score) return PLAYER_1_WINS;
        if (player2.score > player1.score) return PLAYER_2_WINS;
        return DRAW;
    }
    return ONGOING;
}

void Game::gameTurn() {
    //Originally declared this with an if-statement but it wouldn't let me do that.
    //Ternaries are confusing to me but it's the only way I could get it to work.
    Player& current = (currentPlayer == 1) ? player1 : player2;

    char moveDirection;
    std::string input;
    do {
        std::cout << "Player " << currentPlayer << " "
                  << (currentPlayer == 1 ? 'X' : 'O')
                  << ": Select a direction (W/A/S/D): ";
        std::getline(std::cin, input);

        if (input.empty()) continue;  // user just hit enter
        moveDirection = std::toupper(input[0]); // only take the first char
    } while (moveDirection != 'W' && moveDirection != 'A' &&
             moveDirection != 'S' && moveDirection != 'D');

    //My original movement logic was extremely dense. I used AI this time
    //around to help me refactor it.
    int dRow = 0, dCol = 0;

    switch (moveDirection) {
        case 'W': dRow = -1; break;
        case 'A': dCol = -1; break;
        case 'S': dRow = 1; break;
        case 'D': dCol = 1; break;
        default:
            std::cout << "Invalid direction!\n";
            return;
    }

    int newRow = current.row;
    int newCol = current.col;

    while (true) {
        int nextRow = newRow + dRow;
        int nextCol = newCol + dCol;

        if (nextRow < 0 || nextRow >= 8 || nextCol < 0 || nextCol >= 8)
            break;

        BoardElement nextCell = board.getCell(nextRow, nextCol);

        if (nextCell == WALL || (nextCell == PLAYER_1 && currentPlayer == 2) ||
            (nextCell == PLAYER_2 && currentPlayer == 1))
            break;

        if (nextCell == CHIP) current.score++;

        board.setCell(newRow, newCol, EMPTY); // clear old spot
        board.setCell(nextRow, nextCol, currentPlayer == 1 ? PLAYER_1 : PLAYER_2);

        newRow = nextRow;
        newCol = nextCol;
    }

    current.row = newRow;
    current.col = newCol;

    currentPlayer = (currentPlayer == 1) ? 2 : 1;
}
