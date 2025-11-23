#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include <iostream>
#include "Connect4.h"

// =============================================================================
// DVD BOUNCING SQUARE DEMO
// =============================================================================
void dvdDemo(SDL_Renderer* renderer, SDL_Window* window)
{
    const int WINDOW_WIDTH = 800;
    const int WINDOW_HEIGHT = 600;
    const int SQUARE_SIZE = 100;
    
    // Color definitions
    // Colors in ABGR format (SDL2_gfx uses ABGR byte order)
    const Uint32 foregroundColor = 0xFFB6599B; // A=FF, B=B6, G=59, R=9B (purple)
    
    // Square position and velocity
    float x = 100.0f;
    float y = 100.0f;
    float vx = 3.0f;  // Horizontal velocity
    float vy = 2.0f;  // Vertical velocity
    
    bool running = true;
    SDL_Event event;
    
    while (running)
    {
        // Handle events
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }
            else if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                {
                    running = false;
                }
            }
        }
        
        // Update square position
        x += vx;
        y += vy;
        
        // Bounce off walls
        if (x <= 0 || x + SQUARE_SIZE >= WINDOW_WIDTH)
        {
            vx = -vx;
            x = (x <= 0) ? 0 : WINDOW_WIDTH - SQUARE_SIZE;
        }
        
        if (y <= 0 || y + SQUARE_SIZE >= WINDOW_HEIGHT)
        {
            vy = -vy;
            y = (y <= 0) ? 0 : WINDOW_HEIGHT - SQUARE_SIZE;
        }
        
        // Clear screen with background color
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // White
        SDL_RenderClear(renderer);
        
        // Draw the bouncing square
        boxColor(renderer, 
                 static_cast<int>(x), 
                 static_cast<int>(y), 
                 static_cast<int>(x + SQUARE_SIZE), 
                 static_cast<int>(y + SQUARE_SIZE), 
                 foregroundColor);
        
        // Present the rendered content
        SDL_RenderPresent(renderer);
        
        // Small delay to control frame rate (~60 FPS)
        SDL_Delay(16);
    }
}

// =============================================================================
// CONNECT 4 GAME
// =============================================================================
void connect4Game(SDL_Renderer* renderer, SDL_Window* window)
{
    Connect4 game;
    bool running = true;
    int mouseCol = 0;
    SDL_Event event;
    
    while (running)
    {
        // Handle events
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }
            else if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                {
                    running = false;
                }
                else if (event.key.keysym.sym == SDLK_r)
                {
                    game.reset();  // Reset game with 'R' key
                }
            }
            else if (event.type == SDL_MOUSEMOTION)
            {
                mouseCol = event.motion.x / 100;  // Determine column from mouse position
                if (mouseCol >= 7) mouseCol = 6;
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN)
            {
                game.play(mouseCol);  // Play in the column where mouse clicked
            }
        }
        
        // Clear screen with blue background
        SDL_SetRenderDrawColor(renderer, 29, 100, 249, 255);
        SDL_RenderClear(renderer);
        
        // Draw the Connect4 board
        game.draw(renderer, mouseCol);
        
        // Present the rendered content
        SDL_RenderPresent(renderer);
        
        // Small delay to control frame rate (~60 FPS)
        SDL_Delay(16);
    }
}


// =============================================================================
// MAIN FUNCTION
// =============================================================================
int main(int argc, char* argv[]) 
{
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) 
    {
        std::cerr << "SDL failed: " << SDL_GetError() << '\n';
        return 1;
    }
 
    // Create window
    // TODO FOR ASSIGNMENT: Change the window title to something unique!
    SDL_Window* window = SDL_CreateWindow("DVD Bouncing Square Demo",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        800, 600, SDL_WINDOW_SHOWN);
 
    if (!window) 
    {
        std::cerr << "Window failed: " << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    // Create renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        std::cerr << "Renderer failed: " << SDL_GetError() << '\n';
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // =========================================================================
    // SELECT WHICH DEMO TO RUN
    // =========================================================================
    
    // Run the DVD bouncing square demo
    dvdDemo(renderer, window);
    
    // TO USE CONNECT4 INSTEAD:
    // 1. Comment out the line: dvdDemo(renderer, window);
    // 2. Uncomment the line below:
    // connect4Game(renderer, window);
    
    // =========================================================================
    
    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
