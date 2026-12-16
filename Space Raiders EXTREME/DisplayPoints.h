#ifndef DISPLAY_POINTS_H
#define DISPLAY_POINTS_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include <string>

/*
Displays the amount of points the player has earned.
*/
class DisplayPoints {
private:
	SDL_Renderer* r = nullptr;
	SDL_Surface* bodySurface = nullptr;
	SDL_Texture* mTexture = nullptr;
	SDL_Surface* text = nullptr;

	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect destination = { 0.0f, 0.0f, 0.0f, 0.0f };

	TTF_Font* mFont = nullptr;

	// Size dimensions
	int width = 49;
	int height = 12;
	int points = 0;
	int prevPoints = 0;

	// Where the points display is positioned.
	float xPos = 200.0f;
	float yPos = 20.0f;

	std::string prevNumStr = "0";

public:
	DisplayPoints(SDL_Renderer* r, int points);
	DisplayPoints();
	~DisplayPoints();
	void setClassParameters(SDL_Renderer* r, int points);
	void setupSceneData();
	void update(int points);
	void render();
};


#endif