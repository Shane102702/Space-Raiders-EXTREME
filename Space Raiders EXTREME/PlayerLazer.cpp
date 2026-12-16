#include "PlayerLazer.h"

PlayerLazer::PlayerLazer(SDL_Renderer* renderer, float lazerX, float lazerY) {
	this->renderer = renderer;
	this->lazerX = lazerX;
	this->lazerY = lazerY;

	// Check if the renderer is found.
	if (renderer == nullptr)
		SDL_Log("The renderer for class Player failed to load.\n");
	std::string fileName = "Bitmaps\\Player\\p_lazer.bmp";
	fileName = SDL_GetBasePath() + fileName;
	bodySurface = SDL_LoadBMP(fileName.c_str());

	// Checks if the body surface is created.
	if (bodySurface == nullptr) {
		SDL_Log("The P-lazer's body surface could not be found.\n");
		return;
	}

	setupSceneData();

	mTexture = SDL_CreateTextureFromSurface(renderer, bodySurface);
	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

PlayerLazer::PlayerLazer() {

}

PlayerLazer::~PlayerLazer() {
	SDL_DestroyTexture(mTexture);
}

void PlayerLazer::setClassParameters(SDL_Renderer* renderer, float lazerX, float lazerY) {
	this->renderer = renderer;
	this->lazerX = lazerX;
	this->lazerY = lazerY;

	// Check if the renderer is found.
	if (renderer == nullptr)
		SDL_Log("The renderer for class Player failed to load.\n");
	std::string fileName = "Bitmaps\\Player\\p_lazer.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());

	// Checks if the body surface is created.
	if (bodySurface == nullptr) {
		SDL_Log("The P-lazer's body surface could not be found.\n");
		return;
	}

	setupSceneData();

	mTexture = SDL_CreateTextureFromSurface(renderer, bodySurface);
	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

void PlayerLazer::render() {
	if (isDestroyed)
		return;
	SDL_RenderTexture(renderer, mTexture, &srcRect, &destination);
}
void PlayerLazer::update() {
	if (!isDestroyed)
		lazerY -= 7.0f;	// The speed at which the lazer is shooting.
	destination.y = lazerY;	// Updates for vertical movement.
}
void PlayerLazer::setupSceneData() {
	// Initialize the initial X and Y location of the lazer. 
	lazerX += 16.0f;

	// Redefine the destination and source rect locations.
	destination = {
		lazerX, lazerY, 1.0f, 5.0f
	};

	srcRect = {
		0.0f, 0.0f, 1.0f, 5.0f
	};
}

float PlayerLazer::getY() {
	return lazerY;
}

float PlayerLazer::getX() {
	return lazerX;
}

/*
* Checks to see if the lazer's Y location passed the maximum range.
*/
bool PlayerLazer::checkPassedMaxDistance() {
	if (lazerY <= initialLazerY - 200)
		return true;
	return false;
}

void PlayerLazer::destroyLaser() {
	isDestroyed = true;
	// Makes it where the destination is too small to be hit.
}

/*
Only called one time per shooting.
*/
void PlayerLazer::resetLaser(float lazerX, float lazerY) {
	this->lazerX = lazerX;
	this->lazerY = lazerY;

	isDestroyed = false;
	destination.w = 1.0f;
	destination.h = 5.0f;
	destination.x = lazerX;
	destination.y = lazerY;
}

bool PlayerLazer::laserDestroyedStatus() {
	return isDestroyed;
}