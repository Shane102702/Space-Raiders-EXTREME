#include "SpaceBackground.h"

/*
A background of space with stars moving!
*/
SpaceBackground::SpaceBackground(SDL_Renderer* r, float width, float height) {
	this->r = r;
	this->width = width;
	this->height = height;

	if (r == nullptr)
		SDL_Log("The renderer for class Background failed to load.\n");
	
	std::string fileName = "Bitmaps\\Backgrounds\\space_background.bmp";
	fileName = SDL_GetBasePath() + fileName;
	this->bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Background's body surface could not be found.\n");
		SDL_Log("Failed to load: %s %s", fileName.c_str(), SDL_GetError());
		return;
	}
	
	setupSceneData();

	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);
	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

/*
Designed for if you use the base constructor, but need to set up parameters. 
Allows the object to function where you can declare an object, but later "define" it,
sort of similar to how heap memory does, but it's on the stack!
*/
void SpaceBackground::setClassParameters(SDL_Renderer* r, float width, float height) {
	this->r = r;
	this->width = width;
	this->height = height;

	if (r == nullptr)
		SDL_Log("The renderer for class Background failed to load.\n");

	std::string fileName = "Bitmaps\\Backgrounds\\space_background.bmp";
	fileName = SDL_GetBasePath() + fileName;
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Background's body surface could not be found.\n");
		return;
	}

	setupSceneData();

	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);
	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

SpaceBackground::~SpaceBackground() {
	SDL_DestroyTexture(mTexture);
}

/* Default constructor. */
SpaceBackground::SpaceBackground() {

}

void SpaceBackground::update() {
	// Updates and moves the stars down as the jet flies!
	for (int i = 0; i < stars.mPoints.size(); i++) {
		stars.mPoints[i].y += 0.1f;
		if (stars.mPoints[i].y > height)
			stars.mPoints[i].y = 0.0f;
	}
}

void SpaceBackground::render() {
	SDL_RenderTexture(r, mTexture, &srcRect, &destination);
	SDL_SetRenderDrawColor(r, 0xFF, 0xFF, 0xFF, 0xFF);
	SDL_RenderPoints(r, stars.mPoints.data(), static_cast<int>(stars.mParticles.size()));
	SDL_SetRenderDrawColor(r, 0x00, 0x00, 0x00, 0x00);
}

void SpaceBackground::render(SDL_Renderer* r) {
	this->r = r;
	SDL_SetRenderDrawColor(r, 0xFF, 0xFF, 0xFF, 0xFF);
	//SDL_RenderTexture(r, mTexture, &srcRect, &destination);
	SDL_RenderPoints(r, stars.mPoints.data(), static_cast<int>(stars.mParticles.size()));
}

void SpaceBackground::setupSceneData() {
	destination.w = width;
	destination.h = height;

	srcRect.w = width;
	srcRect.h = height;


}