#include "Menu.h"

Menu::Menu() {
	mTexture = NULL;
	menuSurface = NULL;
	r = NULL;
}

Menu::Menu(SDL_Renderer* r, const int& width, const int& height) {
	this->r = r;
	this->width = width;
	this->height = height;

	if (r == nullptr) {
		SDL_Log("Renderer could not be found in Menu");
	}

	// The menu options.
	startGame.setClassParameters(r, "Start Game", 0);
	fullScreen.setClassParameters(r, "Full Screen", 1);
	quitGame.setClassParameters(r, "Quit Game", 2);

	setupSceneData();
}

Menu::~Menu() {
	SDL_DestroyTexture(mTexture);
}

void Menu::setClassParameters(SDL_Renderer* r, const int& width, const int& height) {
	this->r = r;
	this->width = width;
	this->height = height;

	if (r == nullptr) {
		SDL_Log("Renderer could not be found in Menu");
	}

	// The menu options.
	startGame.setClassParameters(r, "Start", 0);
	fullScreen.setClassParameters(r, "Full Screen", 1);
	quitGame.setClassParameters(r, "Quit", 2);

	setupSceneData();
}

void Menu::setupSceneData() {
	// Create a surface.
	
	const char* filename = "Bitmaps/Backgrounds/space_raiders_menu_art.bmp";
	menuSurface = SDL_LoadBMP(filename);
	if (menuSurface == nullptr) {
		SDL_Log("Menu Surface: Space raiders menu art failed to load.\n");
		SDL_Log("Failed to load %s: %s", filename, SDL_GetError());
	}

	srcRect.x = 0.0f;
	srcRect.y = 0.0f;
	srcRect.w = static_cast<float>(width);
	srcRect.h = static_cast<float>(height);

	dstRect.x = 0.0f;
	dstRect.y = 0.0f;
	dstRect.w = static_cast<float>(width);
	dstRect.h = static_cast<float>(height);

	setupMenuOptionPositions();

	mTexture = SDL_CreateTextureFromSurface(r, menuSurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
	SDL_DestroySurface(menuSurface);

	mixer.setClassParameters(r);
	mixer.playMenuMusic();
}
void Menu::render() {
	SDL_RenderTexture(r, mTexture, &srcRect, &dstRect);
	startGame.render();
	quitGame.render();
	fullScreen.render();
}

void Menu::setupMenuOptionPositions() {
	float optionDefaultHeight = 150.0f;
	startGame.setPosition((width / 2) - (startGame.getWidth() / 2),
		optionDefaultHeight);

	optionDefaultHeight += fullScreen.getHeight() + 5.0f;
	fullScreen.setPosition((width / 2) - (fullScreen.getWidth() / 2),
		optionDefaultHeight);

	optionDefaultHeight += quitGame.getHeight() + 5.0f;
	quitGame.setPosition((width / 2) - (quitGame.getWidth() / 2),
		optionDefaultHeight);
}
void Menu::update() {
	startGame.setHoverStatus(userOption);
	quitGame.setHoverStatus(userOption);
	fullScreen.setHoverStatus(userOption);
}

void Menu::input() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		// Handles menu selection.
		if (event.type == SDL_EVENT_KEY_DOWN) {
			switch (event.key.scancode) {
				case SDL_SCANCODE_S:
					mixer.playOptionSelectionSound();
					// For going down on the menu options.
					if (userOption < MAX_USER_OPTION)
						userOption++;
					return;
				case SDL_SCANCODE_W:
					mixer.playOptionSelectionSound();
					// For going up on the menu options.
					if (userOption > MIN_USER_OPTION) {
						userOption--;
					}
					return;
				case SDL_SCANCODE_RETURN:
					if (userOption != FULL_SCREEN)
						mixer.stopMenuMusic();
					if (userOption == QUIT_GAME){
						menuRunning = false;	// Exiting the main menu.
					}
					else if (userOption == START_GAME) {
						// Handle starting the game. 
						if (game != nullptr) {
							game->setMenuRunningStatus(true);
						}
						menuRunning = false;	// Exiting the main menu.
					}
					else if (userOption == FULL_SCREEN) {
						if (fullScreenStatus == false)	
							fullScreenStatus = true;
						else
							fullScreenStatus = false;
					}
					return;
			}
		}
	}
}

/*
Allows for control between the main menu, the game screen, option menu, etc. 
This is important for user inputs. If all the menus have a similar function to this,
it allows for control and transitions between different screens.

@param	game	The screen where you start playing the actual game. 
*/
void Menu::setScreens(GameScreen& game) {
	this->game = &game;
}

void Menu::setMenuRunningStatus(bool menuRunning) {
	this->menuRunning = menuRunning;
}
bool Menu::isRunning() {
	return menuRunning;
}

bool Menu::getFullScreenStatus() {
	return fullScreenStatus;
}