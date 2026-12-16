#ifndef ITEM_H
#define ITEM_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include <string>

/*
Base class interface for the items.
*/
class Item {
protected:
	SDL_Renderer* r = nullptr;
	SDL_Surface* bodySurface = nullptr;
	SDL_Texture* mTexture = nullptr;
	SDL_Surface* text = nullptr;

	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect destination = { 0.0f, 0.0f, 0.0f, 0.0f };

	TTF_Font* mFont = nullptr;

	// Size dimensions
	float width = 49.0f;
	float height = 12.0f;
	
	float bmpX = 0;
	float bmpY = 0;

	// Where the points display is positioned.
	float xPos;
	float yPos;
public:
	Item();
	Item(SDL_Renderer* r, float xPos, float yPos);
	~Item();
	virtual void setupSceneData();
	virtual void update();
	virtual void render();
	virtual void function();
	bool isInBounds(float x, float y);
	bool isInBounds(SDL_FRect& playerHurtbox);
	void setPosition(float xPos, float yPos);

};

#endif