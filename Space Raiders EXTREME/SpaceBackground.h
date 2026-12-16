#pragma once
#ifndef SPACE_BACKGROUND_H
#define SPACE_BACKGROUND_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <string>
#include <SDL3/SDL_main.h>
#include <vector>

/*
Represents a group of stars in the background that float like in space. */
struct Particles {

    struct Particle {
        float speed;
        float velocity; // Along a sine qave.

    };
    //std::vector<SDL_FPoint> mPoints;
    std::vector<SDL_FPoint> mPoints;
    std::vector<Particle> mParticles;

    Particles(size_t numberOfPoints) {
        for (int i = 0; i < numberOfPoints; i++) {
            Particle particle;
            SDL_FPoint point = SDL_FPoint{
                static_cast<float>(SDL_rand(256)),
                static_cast<float>(SDL_rand(224))
            };

            // Pushes that point in the array.
            mParticles.push_back(particle);
            mPoints.push_back(point);
        }
    }
};

/*
* Represents the backdrop of the game.
*/
class SpaceBackground {
private:
    float width = 0.0f;
    float height = 0.0f;
    SDL_Renderer* r = nullptr;
    SDL_Surface* bodySurface = nullptr;
    SDL_Texture* mTexture = nullptr;
    SDL_FRect destination = { 0, 0, width, height };   // Rectangle object demonstrating where the background should be. 
    SDL_FRect srcRect = { 0, 0, width, height };

    Particles stars{ 100 };
public:
    SpaceBackground(SDL_Renderer* r, float width, float height);
    SpaceBackground();
    ~SpaceBackground();
    void update();
    void render();
    void render(SDL_Renderer* r);
    void setClassParameters(SDL_Renderer* r, float width, float height);
    void setupSceneData();
};
#endif