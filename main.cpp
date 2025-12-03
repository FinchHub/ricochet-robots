//AI was used to refactor some of my existing code from Project 1, like
//my extremely repetitive movement logic. It was also used to help me out
//with getting the Player reference to work over in Game::gameTurn().
#include <iostream>
#include <limits>
#include "game.h"

int main() {
    int menuOption;

    std::cout << "==== OBJECTIVE ====\n"
              << "This is a modified, simplified version of\n"
              << "Ricochet Robots where each player must try\n"
              << "to collect more chips (C) than the other player.\n"
              << "The player with more chips wins.\n\n";

    while (true) {
        std::cout << "===== RICOCHET ROBOTS =====\n"
                  << "1. Play\n"
                  << "2. Exit\n"
                  << "Make a choice (1-2): ";

        if (std::cin.eof()) {
            std::cout << "\nEOF detected. Exiting.\n";
            return 0;
        }

        if (!(std::cin >> menuOption)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "INVALID MENU OPTION. Enter '1' or '2'.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (menuOption == 1) {
            Game game;

            while (game.status() == ONGOING) {
                game.display();
                game.gameTurn();
            }

            game.display(); 
            Status finalStatus = game.status();
            switch (finalStatus) {
                case PLAYER_1_WINS:
                    std::cout << "Player 1 (X) wins!\n";
                    break;
                case PLAYER_2_WINS:
                    std::cout << "Player 2 (O) wins!\n";
                    break;
                case DRAW:
                    std::cout << "The game is a draw!\n";
                    break;
                default:
                    break;
            }

            while (true) {
                char playAgain;
                std::cout << "\nPlay again? (Y/N): ";
                if (!(std::cin >> playAgain)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    continue;
                }

                if (playAgain == 'Y' || playAgain == 'y') {
                    break; 
                } else if (playAgain == 'N' || playAgain == 'n') {
                    return 0;
                }
            }

        } else if (menuOption == 2) {
            return 0;
        } else {
            std::cout << "INVALID MENU OPTION. Enter '1' or '2'.\n";
        }
    }
}

