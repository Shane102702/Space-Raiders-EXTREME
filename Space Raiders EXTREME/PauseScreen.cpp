#include "PauseScreen.h"

PauseScreen::PauseScreen() {
	r = NULL;
	bodySurface = NULL;
	mTexture = NULL;
	dstRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	gameMenu = NULL;
	game = NULL;
	mixer = NULL;
}
PauseScreen::~PauseScreen() {
	SDL_DestroyTexture(mTexture);
}
void PauseScreen::setClassParameters(SDL_Renderer* r, const int& width, const int& height) {
	this->r = r;
	this->width = width;
	this->height = height;

	if (r == nullptr) {
		SDL_Log("PauseScreen: Renderer could not be loaded.%s\n", SDL_GetError());
		return;
	}
	setupSceneData();
}
void PauseScreen::setupSceneData() {
	bodySurface = SDL_LoadBMP(filename);
	if (bodySurface == nullptr) {
		SDL_Log("PauseScreen: Could not load file.\n");
		return;
	}

	// Get format details.
	const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
	// Get color palette.
	SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);
	Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
	SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);
	if (mTexture == nullptr) {
		SDL_Log("PauseScreen: Could not load texture\n");
		return;
	}

	SDL_DestroySurface(bodySurface);

	float xPos = (width / 2) - (MENU_WIDTH / 2);
	float yPos = (height / 2) - (MENU_HEIGHT / 2);

	srcRect = { 0.0f, 0.0f, MENU_WIDTH, MENU_HEIGHT };
	dstRect = { xPos, yPos, MENU_WIDTH, MENU_HEIGHT };

	setButtonParameters();

	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

void PauseScreen::setButtonParameters() {
	continueButton.setClassParameters(r, "Bitmaps\\Pause_Menu\\continue_button.bmp", 0);
	exitButton.setClassParameters(r, "Bitmaps\\Pause_Menu\\exit_button.bmp", 1);

	const float INITIAL_MARGIN_DEPTH = 15.0f;	// How deep the first pause button is down relative to top of pause menu.
	float buttonYPos = MENU_HEIGHT + INITIAL_MARGIN_DEPTH;
	continueButton.setPosition(static_cast<float>(width), buttonYPos);

	const float MARGIN_DEPTH_BETWEEN_BUTTONS = 8.0f;
	buttonYPos += MARGIN_DEPTH_BETWEEN_BUTTONS + continueButton.getHeight();

	exitButton.setPosition(static_cast<float>(width), buttonYPos);

}

void PauseScreen::input() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		// Handles menu selection.
		if (event.type == SDL_EVENT_KEY_DOWN) {
			switch (event.key.scancode) {
			case SDL_SCANCODE_S:
				if (mixer != nullptr)
					mixer->playOptionSelectionSound();
				// For going down on the menu options.
				if (userOption < 1)
					userOption++;
				return;
			case SDL_SCANCODE_W:
				if (mixer != nullptr)
					mixer->playOptionSelectionSound();
				// For going up on the menu options.
				if (mixer != nullptr) {

				}
				if (userOption > 0) {
					userOption--;
				}
				return;
			case SDL_SCANCODE_RETURN:
				if (userOption == EXIT_CODE) {
					// Handle exiting the game.
					game->resetGame();
					game->setMenuRunningStatus(false);
					gameMenu->setMenuRunningStatus(true);
					userOption = 0;	// Resets the user option to always start on top.
					mixer->stopMenuMusic();
				}
				else if (userOption == CONTINUE_CODE) {
					if (mixer != nullptr)
						mixer->playPauseSound();
					menuRunning = false;
					game->setMenuRunningStatus(true);
				}
				return;
			}
		}
	}
}
void PauseScreen::render() {
	SDL_RenderTexture(r, mTexture, &srcRect, &dstRect);
	continueButton.render();
	exitButton.render();
}
void PauseScreen::update() {
	continueButton.setHoverStatus(userOption);
	exitButton.setHoverStatus(userOption);
}
void PauseScreen::setScreens(GameScreen& game, Menu& gameMenu) {
	this->game = &game;
	this->gameMenu = &gameMenu;
}

void PauseScreen::setMenuRunningStatus(bool menuRunning) {
	this->menuRunning = menuRunning;
}
bool PauseScreen::isRunning() {
	return menuRunning;
}

void PauseScreen::setSoundMixer(SoundMixer& m) {
	this->mixer = &m;
}