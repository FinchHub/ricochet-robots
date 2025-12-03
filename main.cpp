/* AI was used to hold my hand through a lot of this
* since it's all new to me. That said, I hand-typed all the
* code myself, tried to do it myself as much as I could,
* and only really struggled when I had to implement
* the different game states. Overall, this was a really fun 
* project and was actually a lot more enjoyable than I thought
* it would've been! Even if the game's pretty unbalanced.*/
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <iostream>
#include <limits>
#include "game.h"

enum ProgramState {
    MENU,
    GAME,
    GAME_OVER,
    EXITING
};

int main(int argc, char** argv) {
    const int WINDOW_WIDTH = 640;
    const int WINDOW_HEIGHT = 640;
    
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        printf("Error Initializing SDL: %s\n", SDL_GetError());
    }
    SDL_Window* window = SDL_CreateWindow("Ricochet Robots", SDL_WINDOWPOS_CENTERED,
                                                             SDL_WINDOWPOS_CENTERED,
                                                             800, 600,
                                                             SDL_WINDOW_SHOWN);
    
    if (TTF_Init() != 0) {
        std::cerr << "TTF_Init Error: " << TTF_GetError() << "\n";
        return 1;
    }

    TTF_Font* font = TTF_OpenFont("assets/blocky.ttf", 42);
    TTF_Font* scoreFont = TTF_OpenFont("assets/blocky.ttf", 16);
    if (!font || !scoreFont) {
        std::cerr << "Font failed to load! " << TTF_GetError() << "\n";
    }
    

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED
    );

    ProgramState state = MENU;
    bool running=true;
    SDL_Event event;

    Game game;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;

            }
            if (state == GAME) {
                if (event.type == SDL_KEYDOWN) {
                    switch (event.key.keysym.sym) {
                        case SDLK_w: game.moveDir(UP); break;
                        case SDLK_a: game.moveDir(LEFT); break;
                        case SDLK_s: game.moveDir(DOWN); break;
                        case SDLK_d: game.moveDir(RIGHT); break;
                    }
                    game.gameTurn();

                    if (game.status() != ONGOING) {
                        state = GAME_OVER;
                    }
                }
            } else if (state == GAME_OVER) {
                if (event.type == SDL_KEYDOWN) {
                    if (event.key.keysym.sym == SDLK_y) {
                        game = Game{};
                        state = GAME;
                    } else if (event.key.keysym.sym == SDLK_n) {
                        running = false;
                        }
                    }
                }
            }


    if (state == MENU && event.type == SDL_MOUSEBUTTONDOWN) {
        int mx = event.button.x;
        int my = event.button.y;


        //play button mouse-click func
        if (mx >=50 && mx <=250 && my >=200 && my <=500) {
            state = GAME;
        }

        // exit button mouse-click func
        if (mx >= 550 && mx <=750 && my >=400 && my <=500) {
            running = false;
        }
    }

    if (state == MENU) {
        //Title
        SDL_Surface* titleSurface = TTF_RenderText_Solid(font, "RICOCHET ROBOTS", {255, 255, 255, 0});
        SDL_Texture* titleTexture = SDL_CreateTextureFromSurface(renderer, titleSurface);
        SDL_FreeSurface(titleSurface);
        
        int tw, th;
        SDL_QueryTexture(titleTexture, nullptr, nullptr, &tw, &th);

        SDL_Rect titleRect = {
            (800 - tw) / 2,
            50,
            tw,
            th
        };

        SDL_RenderCopy(renderer, titleTexture, nullptr, &titleRect);
        SDL_DestroyTexture(titleTexture);

        //play button
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
        SDL_Rect playButton = {50, 400, 200, 100};
        SDL_RenderFillRect(renderer, &playButton);
        
        SDL_Surface* playSurface = TTF_RenderText_Blended(font, "Play", {0, 0, 0, 255});
        SDL_Texture* playTexture = SDL_CreateTextureFromSurface(renderer, playSurface);
        SDL_Rect playTextRect = {playButton.x + 10, playButton.y + 20, playSurface->w, playSurface->h};
        SDL_RenderCopy(renderer, playTexture, NULL, &playTextRect);
        SDL_DestroyTexture(playTexture);
        SDL_FreeSurface(playSurface);
        


        //Exit button
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
        SDL_Rect exitButton = {550, 400, 200, 100};
        SDL_RenderFillRect(renderer, &exitButton);
        SDL_Surface* exitSurface = TTF_RenderText_Blended(font, "Exit", {0, 0, 0, 255});
        SDL_Texture* exitTexture = SDL_CreateTextureFromSurface(renderer, exitSurface);
        SDL_Rect exitTextRect = {exitButton.x + 20, exitButton.y + 20, exitSurface->w, exitSurface->h};
        SDL_RenderCopy(renderer, exitTexture, NULL, &exitTextRect);
        SDL_DestroyTexture(exitTexture);
        SDL_FreeSurface(exitSurface);
        


       
        SDL_RenderPresent(renderer);
    }

    if (state == GAME) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        game.display(renderer, scoreFont);
        SDL_RenderPresent(renderer);
    }

    if (state == GAME_OVER) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        Status result = game.status();
        const char* msg;

        if (result == PLAYER_1_WINS) {
            msg = "Player 1 Wins!";
        } else if (result == PLAYER_2_WINS) {
            msg = "Player 2 Wins!";
        } else { msg = "Draw!"; }

        SDL_Surface* surface = TTF_RenderText_Blended(font, msg, {255,255,255,255});
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

        SDL_Rect rect = { 130, 200, surface->w, surface->h };
        SDL_RenderCopy(renderer, texture, NULL, &rect);

        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);

        SDL_Surface* promptSurface = TTF_RenderText_Blended(scoreFont, "Play again? (Y/N)", {255,255,255,255});
        SDL_Texture* promptTexture = SDL_CreateTextureFromSurface(renderer, promptSurface);

        SDL_Rect promptRect = { 280, 300, promptSurface->w, promptSurface->h };
        SDL_RenderCopy(renderer, promptTexture, NULL, &promptRect);

        SDL_FreeSurface(promptSurface);
        SDL_DestroyTexture(promptTexture);

        SDL_RenderPresent(renderer);
        }
    }

    TTF_CloseFont(scoreFont);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

