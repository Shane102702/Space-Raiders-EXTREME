#include "HealthBar.h"

HealthBar::HealthBar(SDL_Renderer* r, float health) {
	this->r = r;
	this->health = health;

	if (r == nullptr)
		SDL_Log("The renderer for class HealthBar failed to load.\n");

	std::string fileName = "Bitmaps\\healthbar.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The HealthBar's body surface could not be found.\n");
		return;
	}

	setupSceneData();
}

/*
Base constructor. 
*/
HealthBar::HealthBar() {

}

/*
Allows for class parameters to be inserted at a later time. 
*/
void HealthBar::setClassParameters(SDL_Renderer* r, float health) {
	this->r = r;
	this->health = health;

	if (r == nullptr)
		SDL_Log("The renderer for class HealthBar failed to load.\n");

	std::string fileName = "Bitmaps\\healthbar.bmp";
	fileName = SDL_GetBasePath() + fileName;
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The HealthBar's body surface could not be found.\n");
		return;
	}

	setupSceneData();
}

HealthBar::~HealthBar() {
	SDL_DestroyTexture(mTexture);
}

void HealthBar::setupSceneData() {
	// Get format details.
	const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
	// Get color palette.
	SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);

	Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
	SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

	destination = { xPos, yPos, width, height };

	// Setting which sprite in the BMP file will be used.
	srcRect = { bmpX, bmpY, width, height };
	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);

	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

void HealthBar::update(float& health) {
	this->health = health;
	determineHealthBarStatus();
}

void HealthBar::render() {
	SDL_RenderTexture(r, mTexture, &srcRect, &destination);
}

/*
Depending on the health, calculates the X and Y position on the bitmap.
*/
void HealthBar::determineHealthBarStatus() {
	if (static_cast<int>(health) % 2 == 0) {
		bmpX = 0;
	}
	else {
		bmpX = width;
	}
	bmpY = (static_cast<int>(health) / 2) * height;

	// Places the updates BMP locations on the soruce rectangle.
	srcRect.x = bmpX;
	srcRect.y = bmpY;
}