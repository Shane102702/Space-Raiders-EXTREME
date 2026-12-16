#include "Explosion.h"

Explosion::Explosion(SDL_Renderer* r, float xPos, float yPos) {
	this->r = r;
	this->xPos = xPos;
	this->yPos = yPos;
	if (r == nullptr)
		SDL_Log("The renderer for class Explosion failed to load.\n");
	std::string fileName = "Bitmaps\\Special_Effects\\Explosion.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Explosion's body surface could not be found.\n");
		return;
	}

	setupSceneData();
}
Explosion::Explosion() {
	// No implementation needed, just a default constructor.
}

Explosion::~Explosion() {
	SDL_DestroyTexture(mTexture);
}

/*
Sets the renderer of the class. 

@param	r	The renderer of the class. 
*/
void Explosion::setRenderer(SDL_Renderer* r) {
	this->r = r;
	if (r == nullptr)
		SDL_Log("The renderer for class Explosion failed to load.\n");
	std::string fileName = "Bitmaps\\Special_Effects\\Explosion.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Explosion's body surface could not be found.\n");
		return;
	}

	setupSceneData();
}

void Explosion::render() {
	if (finished)	return;
	SDL_RenderTexture(r, mTexture, &srcRect, &destination);
}
void Explosion::update() {
	if (finished)	return;
	bmpX += explosionWidth;
	srcRect.x = bmpX;
	if (bmpX >= (explosionWidth * 8)) {
		finished = true;
	}
}
void Explosion::setupSceneData() {
	// Get format details.
	const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
	// Get color palette.
	SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);

	Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
	SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

	destination = { xPos, yPos, explosionWidth, explosionHeight};

	// Setting which sprite in the BMP file will be used.
	srcRect = { bmpX, bmpY, explosionWidth, explosionHeight };
	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);

	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

/*
Checks if the explosion animation is finished, allowing for outside sources to delete the class.

@return	finished	Whether or not the animation is finished.
*/
bool Explosion::isFinished() {
	return finished;
}

/*
Allows the explosion to be recreated when needed.
*/
void Explosion::respawnExplosion(float xPos, float yPos) {
	this->xPos = xPos;
	this->yPos = yPos;

	destination.x = xPos;
	destination.y = yPos;

	bmpX = 0.0f;
	srcRect.x = bmpX;

	finished = false;
}