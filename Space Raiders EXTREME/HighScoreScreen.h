#ifndef HIGH_SCORE_SCREEN_H
#define HIGH_SCORE_SCREEN_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

class HighScoreScreen{
private:
	SDL_Renderer* r = NULL;
	SDL_Texture* mTexture = NULL;
	SDL_Surface* bodySurface = NULL;

	SDL_FRect srcRect = { 0, 0, 0, 0 };
	SDL_FRect dstRect = { 0, 0, 0, 0 };

	const char* fileName = "Add a filename later.";
	int width;
	int height;
	
public:
	HighScoreScreen();
	~HighScoreScreen();
	void setClassParameters(SDL_Renderer* r, int& width, int& height);
	void setupSceneData();
	void render();
	void input();
	void update();
};

#endif