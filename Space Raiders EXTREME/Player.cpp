#include "Player.h"

Player::Player(SDL_Renderer* r, int width, int height) {
	this->width = width;
	this->height = height;
	this->r = r;
	if (r == nullptr)
		SDL_Log("The renderer for class Player failed to load.\n");
	std::string fileName = "Bitmaps\\Player\\Spaceship.bmp";
	fileName = SDL_GetBasePath() + fileName;
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("Failed to load %s: %s", fileName.c_str(), SDL_GetError());
		return;
	}
	setupSceneData();
}
/*
Default constructor!

Initializes parameters to be nothing. That way, setClassParameters can reset 
the parameters after the default constructor is called.
*/
Player::Player() {
	mTexture = nullptr;
	height = 0;
	width = 0;

}
void Player::setClassParameters(SDL_Renderer* r, int width, int height) {
	this->width = width;
	this->height = height;
	this->r = r;
	if (r == nullptr)
		SDL_Log("The renderer for class Player failed to load.\n");
	std::string fileName = "Bitmaps\\Player\\Spaceship.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Player's body surface could not be found.\n");
		return;
	}
	setupSceneData();
}

Player::~Player() {
	SDL_DestroyTexture(mTexture);
}

void Player::render() {
	if (isHurt) {
		// Turns into red color for short period depicting hurt.
		SDL_SetTextureColorMod(mTexture, 0xFF, 0x00, 0x00);
		isHurt = false;
	}
	else
		SDL_SetTextureColorMod(mTexture, 0xFF, 0xFF, 0xFF);
	SDL_RenderTexture(r, mTexture, &srcRect, &destination);
}
void Player::update() {

	// Updates the character position.
	if (moveLeft) {
		if (moveUp || moveDown) {
			speed = 4 / 1.41f;
		}
		else {
			speed = 4.0f;
		}
		if (xLocationOnScreen >= 0)
			xLocationOnScreen -= speed;
		bmpX = 31.0f;
	}
	if (moveRight) {
		// For right up or right down movements. 
		if (moveUp || moveDown) {
			speed = 4 / 1.41f;	// Divide the speed by the square root of 2.
		}
		else {
			speed = 4.0f;	// Normal speed for horizontal or vertical movements. 
		}
		if (xLocationOnScreen <= (width - shipWidth))
			xLocationOnScreen += speed;
		bmpX = 62.0f;
	}
	if (moveUp) {
		if (yLocationOnScreen >= 0)
			yLocationOnScreen -= speed;
	}
	if (moveDown) {
		if (yLocationOnScreen <= (height - shipHeight))
			yLocationOnScreen += speed;
	}
	else if (!moveLeft && !moveRight || moveLeft && moveRight) {
		bmpX = 0;
	}

	
	destination.x = xLocationOnScreen;
	destination.y = yLocationOnScreen;
	srcRect.x = bmpX;	// Responsible for locating the sprite.

	updateHurtbox();

}

/*
Updates the player's hurtbox according to its location.
*/
void Player::updateHurtbox() {
	hurtboxX = xLocationOnScreen + ((shipWidth - hurtboxDimension) / 2);
	hurtboxY = yLocationOnScreen + ((shipHeight - hurtboxDimension) / 2);
	hurtbox.x = hurtboxX;
	hurtbox.y = hurtboxY;
}

void Player::input() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		float xMouse, yMouse;
		SDL_MouseButtonFlags mouse = SDL_GetMouseState(&xMouse, &yMouse);
		if (event.type == SDL_EVENT_QUIT)
			running = false;
		if (event.type == SDL_EVENT_KEY_DOWN) {
			switch (event.key.scancode) {
			case SDL_SCANCODE_A: moveLeft = true; break;
			case SDL_SCANCODE_D: moveRight = true; break;
			case SDL_SCANCODE_S: moveDown = true; break;
			case SDL_SCANCODE_W: moveUp = true; break;
			case SDL_SCANCODE_SPACE: 
				// Handle the lazer shooting.
				shooting = true;
				
				break;
			default: break;
			}
		}
		else if (event.type == SDL_EVENT_KEY_UP) {
			switch (event.key.scancode) {
			case SDL_SCANCODE_A: moveLeft = false; break;
			case SDL_SCANCODE_D: moveRight = false; break;
			case SDL_SCANCODE_S: moveDown = false; break;
			case SDL_SCANCODE_W: moveUp = false; break;
			default: break;
			}
		}
	}
}
void Player::setupSceneData() {
	// Get format details.
	const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
	// Get color palette.
	SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);

	Uint32 colorKey = SDL_MapRGB(details, palette, 0xFF, 0xFF, 0xFF);
	SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

	// The initial destination of the ship.
	xLocationOnScreen = width / 2 - (shipWidth / 2);	// Perfectly centered on the X axis.
	destination = { xLocationOnScreen, yLocationOnScreen, shipWidth, shipHeight };

	// Setting which sprite in the BMP file will be used.
	srcRect = { bmpX, bmpY, shipWidth, shipHeight };
	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);

	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

bool Player::isRunning() {
	return running;
}

/*
* Returns whether or not the player used the shooting mechanic.
* The purpose of this is to allow shooting from outside this class.
*/
bool Player::isShootingLazer() {
	bool temp = shooting;
	shooting = false;	// Resets the shooting.
	return temp;
}

float Player::getX() {
	return xLocationOnScreen;
}

float Player::getY() {
	return yLocationOnScreen;
}

/*
Returns the width of the player's ship.

@return		shipWidth	The width of the player's ship.
*/
float Player::getWidth() {
	return shipWidth;
}

// Sets whether the player will be moving these locations.
// These are for OUTSIDE use in the InputHandler class.
void Player::setMoveUp(bool moveUp) {
	this->moveUp = moveUp;
}
void Player::setMoveDown(bool moveDown) {
	this->moveDown = moveDown;
}
void Player::setMoveLeft(bool moveLeft) {
	this->moveLeft = moveLeft;
}
void Player::setMoveRight(bool moveRight) {
	this->moveRight = moveRight;
}
void Player::setShooting(bool shooting) {
	this->shooting = shooting;
}

/*
Returns the player's hurtbox so it can be used according to outside hurtboxes.

@return	hurtbox	The player's rectangular hurtbox.
*/
SDL_FRect Player::getPlayerHurtbox() {
	return hurtbox;
}

void Player::setPlayerHurtStatus(bool isHurt) {
	this->isHurt = isHurt;
}

void Player::resetPlayer() {
	xLocationOnScreen = xLocationOnScreen = width / 2 - (shipWidth / 2);	// Perfectly centered on the X axis.
	yLocationOnScreen = 150;

	destination.x = xLocationOnScreen;
	destination.y = yLocationOnScreen;
}

void Player::setInvincible() {
	invincibilityStatus = true;
}

bool Player::getInvincibilityStatus() {
	return invincibilityStatus;
}

void Player::handleInvincibilityTimeLimit(bool music) {
	if (music)
		invincibilityStatus = true;
	else
		invincibilityStatus = false;
}