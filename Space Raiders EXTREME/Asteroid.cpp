#include "Asteroid.h"

float Asteroid::fallSpeed = 1.0f;

Asteroid::Asteroid(SDL_Renderer *r) : Enemy(r) {
	this->r = r;
	if (r == nullptr)
		SDL_Log("The renderer for class Asteroid failed to load.\n");
	std::string fileName = "Bitmaps\\Enemy_Sprites\\asteroid.bmp";
	fileName = SDL_GetBasePath() + fileName;
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Asteroid's body surface could not be found.\n");
		return;
	}
	setupEnemyData();
	enemySpeed = 2.0f;
	bmpSpriteVersion = static_cast<float>(SDL_rand(2));
	bmpX = bmpSpriteVersion * enemyWidth;
	bmpY = 0;

	// Setting which sprite in the BMP file will be used.
	srcRect = { bmpX, bmpY, enemyWidth, enemyHeight };
	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);

	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

Asteroid::~Asteroid() {
	SDL_DestroyTexture(mTexture);
}

void Asteroid::setupEnemyData(){
	// Get format details.
	const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
	// Get color palette.
	SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);
	Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
	SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

	// Set up the X and Y position, width and height here.
	enemyWidth = 29.0f;
	enemyHeight = 27.0f;
	xPos = static_cast<float>(SDL_rand(256 - static_cast<int>(enemyWidth)));
	yPos = -enemyHeight;	// Start off the screen!

	destination = { xPos, yPos, enemyWidth, enemyHeight};

	chanceOfSpawningHealer = 10;
}

void Asteroid::updateEnemy() {
	//yPos += 2.0f;
	yPos += fallSpeed;
	destination.y = yPos;
}

float Asteroid::getX() {
	return xPos;
}

float Asteroid::getY() {
	return yPos;
}

float Asteroid::getWidth() {
	return enemyWidth;
}

float Asteroid::getHeight() {
	return enemyHeight;
}

void Asteroid::updateSpeed() {
	fallSpeed += 0.1f;
}

void Asteroid::resetFallSpeed() {
	fallSpeed = 1.0f;
}