#ifndef MENU_H
#define MENU_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <iostream>
#include <vector>

#include "GameScreen.h"
#include "SoundMixer.h"

/*
Represents menu options.
*/
class MenuOption {
private:
	SDL_Renderer* r = NULL;
	SDL_Texture* mTexture = NULL;
	SDL_Surface* text = NULL;
	SDL_FRect dstRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	
	TTF_Font* mFont = nullptr;

	bool isSelected = false;	// Whether or not the option is selected.
	bool isHovered = false;		// Whether or not the option is hovered.
	float xPos = 0.0f;
	float yPos = 0.0f;
	const char* title;

	int baseOptionNum = 0;	// The text's option number. 
	const int MIN_OPTION_NUM = 0;
	const int MAX_OPTION_NUM = 1;
	//If the player's input matches, then this option is selected.

public:
	MenuOption() {
		title = "";

	}
	MenuOption(SDL_Renderer* r, const char* title, int baseOptionNum) {
		this->r = r;
		this->title = title;
		this->baseOptionNum = baseOptionNum;
		
		if (r == nullptr) {
			SDL_Log("Menu option failed to render\n");
		}
		setupSceneData();
	}

	~MenuOption() {
		SDL_DestroyTexture(mTexture);
	}

	void setClassParameters(SDL_Renderer* r, const char* title, int baseOptionNum) {
		this->r = r;
		this->title = title;
		this->baseOptionNum = baseOptionNum;

		if (r == nullptr) {
			SDL_Log("Menu option failed to render\n");
		}
		setupSceneData();
	}

	void setupSceneData() {
		if (TTF_Init() == NULL) {
			SDL_Log("Couldn't initialize SDL_ttf: %s\n", SDL_GetError());
			return;
		}
		// Check if the font is loaded.
		std::string fontFilename = "Fonts\\ConnectionIi-2wj8.otf";
		mFont = TTF_OpenFont(fontFilename.c_str(), 12.0f);
		if (!mFont) {
			SDL_Log("Couldn't open font: %s\n", SDL_GetError());
			return;
		}
		SDL_Color textColor = { 255, 255, 255, 255 };
		text = TTF_RenderText_Solid(mFont, title, 0, textColor);
		// Check if text surface is created, then create one.
		if (text) {
			mTexture = SDL_CreateTextureFromSurface(r, text);
			SDL_DestroySurface(text);
		}
		// Check if the texture is created. 
		if (!mTexture) {
			SDL_Log("Couldn't create text: %s\n", SDL_GetError());
			return;
		}
		// Sets the size and location of the texts. 
		int w;
		int h;

		TTF_GetStringSize(mFont, title, std::strlen(title), &w, &h);

		srcRect = { 10.0f, 10.0f, static_cast<float>(w), static_cast<float>(h) };
	}

	void render() {
		SDL_Color textColor = { 255, 255, 255, 255 };
		if (isHovered) {
			SDL_SetTextureColorMod(mTexture, 250, 250, 250);
		}
		else {
			SDL_SetTextureColorMod(mTexture, 150, 150, 150);
		}
		SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
		SDL_RenderTexture(r, mTexture, nullptr, &srcRect);
	}
	void update() {

	}
	void input() {

	}

	void setPosition(float xPos, float yPos) {
		srcRect.x = xPos;
		srcRect.y = yPos;
	}

	float getWidth() {
		return srcRect.w;
	}

	float getHeight() {
		return srcRect.h;
	}

	/*
	Checks if the user is hovering the text option.
	*/
	void setHoverStatus(int optionSelection) {
		if (optionSelection == baseOptionNum) {
			isHovered = true;
		}
		else {
			isHovered = false;
		}
	}
};

/*
The main menu class, for starting the game, checking options, quitting, etc. 
*/
class Menu {
private:
	SDL_Renderer* r = NULL;
	SDL_Texture* mTexture = NULL;
	SDL_Surface* menuSurface = NULL;
	SoundMixer mixer;

	int width = 0;
	int height = 0;
	int userOption = 0;	// Selects start game by default.
	const int MIN_USER_OPTION = 0;
	const int MAX_USER_OPTION = 2;

	SDL_FRect srcRect = { 0, 0, 0, 0};
	SDL_FRect dstRect = { 0, 0, 0, 0 };

	MenuOption startGame;
	MenuOption quitGame;
	MenuOption fullScreen;

	bool menuRunning = true;
	bool fullScreenStatus = false;

	// Constants for the screen options, such as start game, quit game, options, etc. 
	const int START_GAME = 0;
	const int FULL_SCREEN = 1;
	const int QUIT_GAME = 2;

	// The screens for the user to play.
	GameScreen* game = NULL;

public:
	Menu(SDL_Renderer* r, const int& width, const int& height);
	Menu();
	~Menu();
	void setupSceneData();
	void setClassParameters(SDL_Renderer* r, const int& width, const int& height);
	void render();
	void update();
	void input();
	void setupMenuOptionPositions();
	void setScreens(GameScreen& game);
	void setMenuRunningStatus(bool menuRunning);
	bool isRunning();
	bool getFullScreenStatus();
};

#endif