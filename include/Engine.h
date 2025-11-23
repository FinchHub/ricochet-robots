#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <string>

class Engine
{
public:
    Engine(const std::string& title, int width, int height,
           const std::string& fontPath, int fontSize, const std::string& soundPath);
    ~Engine();

    void drawCircle(int centerX, int centerY, int radius, SDL_Color color);
    void drawRectangle(int centerX, int centerY, int rectWidth, int rectHeight, SDL_Color color);
    void drawText(const std::string& text, int centerX, int centerY, SDL_Color color);

    void clear(SDL_Color color);
    void flip();

    // Utility drawing helpers
    void drawLine(int x1, int y1, int x2, int y2, SDL_Color color, Uint8 alpha = 255);
    void setBlendMode(SDL_BlendMode mode);
    void getOutputSize(int& outWidth, int& outHeight) const;
    void drawDisc(int centerX, int centerY, int radius, SDL_Color color, Uint8 alpha = 255);

    SDL_Renderer* getRenderer() const;
    void playSound();

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    Mix_Chunk* sound;
};


