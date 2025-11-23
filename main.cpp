#include "Engine.h"
#include "Connect4.h"

#include <SDL2/SDL.h>
#include <iostream>
#include <string>

int main(int /*argc*/, char* /*argv*/[])
{
    try
    {
        Engine engine("Project03 - Connect4", 700, 700, "Ubuntu-Bold.ttf", 24, "move.wav");
        Connect4 game;

        bool running = true;
        int mouseCol = 0;
        SDL_Event event;

        while (running)
        {
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT) running = false;
                else if (event.type == SDL_KEYDOWN)
                {
                    if (event.key.keysym.sym == SDLK_ESCAPE) running = false;
                    else if (event.key.keysym.sym == SDLK_r) game.reset();
                }
                else if (event.type == SDL_MOUSEMOTION)
                {
                    mouseCol = event.motion.x / 100;
                    if (mouseCol >= 7) mouseCol = 6;
                }
                else if (event.type == SDL_MOUSEBUTTONDOWN)
                {
                    const Connect4::Cell currentWinner = game.checkWinner();
                    const bool ongoing = (currentWinner == Connect4::EMPTY) && !game.isFull();
                    if (ongoing && game.play(mouseCol)) engine.playSound();
                }
            }

            engine.clear({29, 100, 249, 255});

            game.draw(engine, mouseCol);

            engine.flip();
            SDL_Delay(16);
        }
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Fatal error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}


