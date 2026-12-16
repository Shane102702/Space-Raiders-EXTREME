#include "DisplayPoints.h"

DisplayPoints::DisplayPoints(SDL_Renderer* r, int points) {
	this->r = r;
	this->points = points;

	if (r == nullptr) {
		SDL_Log("The renderer for class DisplayPoints failed to load.\n");
	}
	setupSceneData();
}

DisplayPoints::DisplayPoints() {

}

DisplayPoints::~DisplayPoints() {
	SDL_DestroyTexture(mTexture);
	mTexture = nullptr;
}

void DisplayPoints::setClassParameters(SDL_Renderer* r, int points) {
	this->r = r;
	this->points = points;

	if (r == nullptr) {
		SDL_Log("The renderer for class DisplayPoints failed to load.\n");
	}
	setupSceneData();
}

void DisplayPoints::setupSceneData() {
	if (!TTF_Init()) {
		SDL_Log("Couldn't initialize SDL_ttf: %s\n", SDL_GetError());
		return;
	}
	std::string fileName = "Fonts\\ConnectionIi-2wj8.otf";
	mFont = TTF_OpenFont(fileName.c_str(), 12.0f);
	if (!mFont) {
		SDL_Log("Couldn't open font: %s\n", SDL_GetError());
		return;
	}
	SDL_Color textColor = { 255, 255, 255, 255 };
	text = TTF_RenderText_Blended(mFont, std::to_string(points).c_str(), 0, textColor);
	if (text) {
		mTexture = SDL_CreateTextureFromSurface(r, text);
		SDL_DestroySurface(text);
	}
	if (!mTexture) {
		SDL_Log("Couldn't create text: %s\n", SDL_GetError());
		return;
	}

	srcRect.x = 10;
	srcRect.y = 10;
	srcRect.w = static_cast<float>(width);
	srcRect.h = static_cast<float>(height);
}
void DisplayPoints::update(int points) {
	this->points = points;
}

void DisplayPoints::render() {
	SDL_Color textColor = { 255, 255, 255, 255 };

	std::string pts = std::to_string(points);
	// Reduces the number of frames being rendered.
	if (pts == prevNumStr && points != 0) {
		SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
		SDL_RenderTexture(r, mTexture, nullptr, &srcRect);
		return;
	}

	prevNumStr = pts;

	text = TTF_RenderText_Solid(mFont, pts.c_str(), 0, textColor);
	if (text) {
		mTexture = SDL_CreateTextureFromSurface(r, text);
		SDL_DestroySurface(text);
	}
	if (!mTexture) {
		SDL_Log("Couldn't create text: %s\n", SDL_GetError());
		return;
	}

	TTF_GetStringSize(mFont, pts.c_str(), pts.length(), &width, &height);
	
	srcRect.w = static_cast<float>(width);
	srcRect.h = static_cast<float>(height);

	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
	SDL_RenderTexture(r, mTexture, nullptr, &srcRect);
}
