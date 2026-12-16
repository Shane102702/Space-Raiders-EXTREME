#ifndef PAUSE_SCREEN_H
#define PAUSE_SCREEN_H

#define SDL_MAIN_HANDLED
#include "GameScreen.h"
#include "Menu.h"
#include "SoundMixer.h"
#include "InputHandler.h"
#include <iostream>
#include <SDL3/SDL.h>

class Button {
private:
	SDL_Renderer* r = NULL;
	SDL_Texture* mTexture = NULL;
	SDL_Surface* mSurface = NULL;
	std::string filename = "";

	const float WIDTH = 123.0f;
	const float HEIGHT = 21.0f;
	int baseOptionNum = 0;

	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect dstRect = { 0.0f, 0.0f, 0.0f, 0.0f };

	bool isHovered = false;

public:
	Button() {
		r = NULL;
		mTexture = NULL;
		mSurface = NULL;
	}
	~Button() {

	}
	void setClassParameters(SDL_Renderer* r, std::string filename, int baseOptionNum) {
		this->r = r;
		this->filename = filename;
		this->baseOptionNum = baseOptionNum;
		if (r == nullptr) {
			SDL_Log("Renderer in class Button could not be loaded.%s\n", SDL_GetError());
			return;
		}
		setupSceneData();
	}
	void setupSceneData() {
		mSurface = SDL_LoadBMP(filename.c_str());
		if (mSurface == nullptr) {
			SDL_Log("PauseScreen: Button: File not found. %s\n", SDL_GetError());
			return;
		}

		// Get format details.
		const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(mSurface->format);
		// Get color palette.
		SDL_Palette* palette = SDL_GetSurfacePalette(mSurface);
		Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
		SDL_SetSurfaceColorKey(mSurface, true, colorKey);

		mTexture = SDL_CreateTextureFromSurface(r, mSurface);
		if (mTexture == nullptr) {
			SDL_Log("PauseScreen: Button: Failed to create texture.%s\n", SDL_GetError());
			return;
		}
		// Set parameters for the rectangles. 
		srcRect.w = WIDTH;
		srcRect.h = HEIGHT;

		dstRect.w = WIDTH;
		dstRect.h = HEIGHT;

		SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
	}
	void render() {
		if (isHovered)
			SDL_SetTextureColorMod(mTexture, 250, 250, 250);
		else
			SDL_SetTextureColorMod(mTexture, 150, 150, 150);

		SDL_RenderTexture(r, mTexture, &srcRect, &dstRect);
	}
	void update() {

	}

	/*
	Sets the position of the pause buttons based on the width of the pause menu. 

	@param	pauseWidth		The width of the entire pause menu.
	@param	pauseHeight		The height of the entire pause menu.
	*/
	void setPosition(float pauseWidth, float buttonYPos) {
		float xPos = (pauseWidth / 2) - (WIDTH / 2);
		dstRect.x = xPos;
		dstRect.y = buttonYPos;
	}

	float getHeight() {
		return HEIGHT;
	}

	void setHoverStatus(int userOption) {
		if (userOption == baseOptionNum)
			isHovered = true;
		else
			isHovered = false;
	}
};

/*
The screen that pops up when you pause the game. 
*/
class PauseScreen {
private:
	SDL_Renderer* r = NULL;
	SDL_Texture* mTexture = NULL;
	SDL_Surface* bodySurface = NULL;

	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect dstRect = { 0.0f, 0.0f, 0.0f, 0.0f };

	const char* filename = "Bitmaps\\Pause_Menu\\pause_menu.bmp";

	const float MENU_WIDTH = 135.0f;
	const float MENU_HEIGHT = 72.0f;
	int width = 0;
	int height = 0;

	int userOption = 0;
	// Constants for the screen options, such as start game, quit game, options, etc. 
	const int CONTINUE_CODE = 0;
	const int EXIT_CODE = 1;

	// Screens
	GameScreen* game;
	Menu* gameMenu;

	bool menuRunning = false;

	Button continueButton;
	Button exitButton;

	SoundMixer* mixer;

	void setButtonParameters();
	
public:
	PauseScreen();
	~PauseScreen();
	void setClassParameters(SDL_Renderer* r, const int& width, const int& height);
	void setupSceneData();
	void input();
	void render();
	void update();
	void setScreens(GameScreen& game, Menu& gameMenu);
	void setMenuRunningStatus(bool menuRunning);
	bool isRunning();
	void setSoundMixer(SoundMixer& m);
};

#endif