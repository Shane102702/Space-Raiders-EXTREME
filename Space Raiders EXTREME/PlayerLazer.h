#ifndef PLAYER_LAZER_H
#define PLAYER_LAZER_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>
#include <string>
/*
* The laser that the player shoots.
* 
*/
class PlayerLazer {
private:
	SDL_Renderer* renderer = nullptr;
	SDL_Surface* bodySurface = nullptr;
	SDL_Texture* mTexture = nullptr;

	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect destination = { 0.0f, 0.0f, 0.0f, 0.0f };

	// Point where the laser starts, according to the player's location.
	float lazerX = 0.0f;
	float lazerY = 0.0f;
	float initialLazerY = 0.0f;

	bool isDestroyed = true;	// Determines whether the laser is destroyed or not.
	
public:
	PlayerLazer(SDL_Renderer* renderer, float lazerX, float lazerY);
	PlayerLazer();
	~PlayerLazer();
	void setClassParameters(SDL_Renderer* renderer, float lazerX, float lazerY);
	void render();
	void update();
	void setupSceneData();
	float getY();
	float getX();
	bool checkPassedMaxDistance();

	// Set parameters for destroying laser and shooting it. 
	void destroyLaser();
	void resetLaser(float lazerX, float lazerY);
	bool laserDestroyedStatus();

};

#endif