#ifndef MAIN_GAME_H
#define MAIN_GAME_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <string>
#include <SDL3/SDL_main.h>
#include <vector>

#include <iostream>

/**
 * Represents the entire calculator body, which includes button and menu functions.
 */
class MainGame {
private:
    SDL_Surface* bodySurface;
    SDL_Renderer* r;
    SDL_Texture* mTexture;
    SDL_FRect destination;
    std::string equation;           // Represents a single equation in string form.

public:
    MainGame(SDL_Renderer* r);
    ~MainGame();
    void render();
    void update();
    void input();
    void setupSceneData();
    bool runningStatus();
};

#endif