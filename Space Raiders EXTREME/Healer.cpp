#include "Healer.h"

Healer::Healer(SDL_Renderer* r, float xPos, float yPos) : Item(r, xPos, yPos) {
	this->r = r;
	this->xPos = xPos;
	this->yPos = yPos;
	if (r == nullptr)
		SDL_Log("The renderer for class Healer failed to load.\n");
	std::string fileName = "Bitmaps\\Item\\energy.bmp";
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
Healer::~Healer() {
	SDL_DestroyTexture(mTexture);
}
void Healer::setupSceneData() {
	// Get format details.
	const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
	// Get color palette.
	SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);
	Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
	SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

	bmpX = 0.0f;
	bmpY = 0.0f;

	width = 9.0f;
	height = 9.0f;

	// Define the rectangles.
	destination = { xPos, yPos, width, height };	// Item location on screen.
	srcRect = { bmpX, bmpY, width, height };		// Sprite location on bitmap.
}
void Healer::update() {

}
void Healer::render() {
	SDL_RenderTexture(r, mTexture, &srcRect, &destination);
}

void Healer::healPlayer(float& playerHealth, float x, float y) {
	// Check x axis.
	if (x <= xPos || x >= (xPos + width))
		return;
	// Then check the y axis.
	if (y <= yPos || y >= (yPos + height))
		return;

	playerHealth += 2;
	// Places a cap on the player's health (10 maximum).
	if (playerHealth > MAX_HEALTH)
		playerHealth = 10;
}

void Healer::healPlayer(float& playerHealth, SDL_FRect& hurtbox) {
	float hurtboxX1 = hurtbox.x;
	float hurtboxX2 = hurtbox.x + hurtbox.w;
	float hurtboxY1 = hurtbox.y;
	float hurtboxY2 = hurtbox.y + hurtbox.h;

	if ((xPos + width) < hurtboxX1 || xPos > hurtboxX2)
		return;
	if ((yPos + height) < hurtboxY1 || yPos > hurtboxY2)
		return;
	playerHealth += 2;
	// Caps the maximum amount of health allowed.
	if (playerHealth > MAX_HEALTH)
		playerHealth = 10;
}