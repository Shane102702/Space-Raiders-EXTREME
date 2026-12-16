#include "HighScoreScreen.h"

HighScoreScreen::HighScoreScreen() {
	// Assignment so the compiler doesn't complain!!!
	r = NULL;
	mTexture = NULL;
	bodySurface = NULL;
	height = 0.0f;
	width = 0.0f;
}
HighScoreScreen::~HighScoreScreen() {
	SDL_DestroyTexture(mTexture);
}
void HighScoreScreen::setClassParameters(SDL_Renderer* r, int& width, int& height) {
	this->r = r;
	this->width = width;
	this->height = height;

	if (r == nullptr) {
		SDL_Log("Could not load renderer in class HighScoreScreen %s\n", SDL_GetError());
		return;
	}

	setupSceneData();
}

void HighScoreScreen::setupSceneData() {

}

void HighScoreScreen::render() {
	SDL_RenderTexture(r, mTexture, &srcRect, &dstRect);
}
void HighScoreScreen::input() {

}
void HighScoreScreen::update() {

}