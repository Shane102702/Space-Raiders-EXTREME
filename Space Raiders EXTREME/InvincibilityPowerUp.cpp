#include "InvincibilityPowerUp.h"

InvincibilityPowerUp::InvincibilityPowerUp() {

}

InvincibilityPowerUp::InvincibilityPowerUp(SDL_Renderer* r, float xPos, float yPos) : Item(r, xPos, yPos){
	if (r == nullptr)
		SDL_Log("The renderer for class InvincibilityPowerUp failed to load.\n");
	std::string fileName = "Bitmaps\\Item\\star_power.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Energy's body surface could not be found.\n");
		return;
	}
	setupSceneData();

	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);
	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}
InvincibilityPowerUp::~InvincibilityPowerUp() {
	SDL_DestroyTexture(mTexture);
}

void InvincibilityPowerUp::setClassParameters(SDL_Renderer* r, float xPos, float yPos) {
	if (r == nullptr)
		SDL_Log("The renderer for class InvincibilityPowerUp failed to load.\n");
	std::string fileName = "Bitmaps\\Item\\star_power.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Energy's body surface could not be found.\n");
		return;
	}
	setupSceneData();

	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);
	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

void InvincibilityPowerUp::setupSceneData() {
	// Get format details.
	const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
	// Get color palette.
	SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);
	Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
	SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

	bmpX = 0.0f;
	bmpY = 0.0f;

	width = 27.0f;
	height = 22.0f;

	// Define the rectangles.
	destination = { xPos, yPos, width, height };	// Item location on screen.
	srcRect = { bmpX, bmpY, width, height };		// Sprite location on bitmap.
}
void InvincibilityPowerUp::update() {

}
void InvincibilityPowerUp::render() {
	SDL_RenderTexture(r, mTexture, &srcRect, &destination);
}