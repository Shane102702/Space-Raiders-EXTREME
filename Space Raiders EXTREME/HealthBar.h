#ifndef HEALTH_BAR_H
#define HEALTH_BAR_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>
#include <string>

/*
Shows how much health the player has. 
*/
class HealthBar {
private:
	SDL_Renderer* r = nullptr;
	SDL_Surface* bodySurface = nullptr;
	SDL_Texture* mTexture = nullptr;


	// For the bitmap
	float bmpX = 0.0f;
	float bmpY = 0.0f;

	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect destination = { 0.0f, 0.0f, 0.0f, 0.0f };

	// Size dimensions
	float width = 49;
	float height = 12;
	float health = 0.0f;

	// Where the healthbar is location
	float xPos = 200.0f;
	float yPos = 20.0f;

public:
	HealthBar(SDL_Renderer* r, float health);
	HealthBar();
	~HealthBar();
	void setupSceneData();
	void setClassParameters(SDL_Renderer* r, float health);
	void update(float& health);
	void render();
	void determineHealthBarStatus();
};

#endif