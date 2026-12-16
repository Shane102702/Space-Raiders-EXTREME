#ifndef EXPLOSION_H
#define EXPLOSION_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>
#include <string>

/*
* Interface for enemy classes. There are different types of enemies!
*
*
*/
class Explosion {
private:
	SDL_Renderer* r = nullptr;
	SDL_Surface* bodySurface = nullptr;
	SDL_Texture* mTexture = nullptr;

	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect destination = { 0.0f, 0.0f, 0.0f, 0.0f };

	// For the bitmap
	float bmpX = 0.0f;
	float bmpY = 0.0f;
	int NUM_FRAMES = 8;

	// For enemy coordinates.
	float xPos = 0.0f;
	float yPos = 0.0f;
	float explosionWidth = 31.0f;
	float explosionHeight = 31.0f;

	bool finished = true;	// Determines whether the explosion animation is finished or not.

public:
	Explosion(SDL_Renderer* r, float xPos, float yPos);
	Explosion();	// Default constructor.
	~Explosion();
	void setRenderer(SDL_Renderer* r);
;	void render();
	void update();
	void setupSceneData();
	bool isFinished();
	void respawnExplosion(float xPos, float yPos);
};

#endif