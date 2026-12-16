#include "Enemy.h"

Enemy::Enemy(SDL_Renderer* r) {
	this->r = r;
	if (r == nullptr)
		SDL_Log("The renderer for class Enemy failed to load.\n");
	std::string fileName = "Bitmaps\\Player\\Spaceship.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The Enemy's body surface could not be found.\n");
		return;
	}

	setupEnemyData();

	// Setting which sprite in the BMP file will be used.
	srcRect = { bmpX, bmpY, enemyWidth, enemyHeight };
	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);

	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}

Enemy::Enemy() {

}

Enemy::~Enemy() {
	SDL_DestroyTexture(mTexture);
}

void Enemy::renderEnemy() {
	if (destroyed)
		return;
	SDL_RenderTexture(r, mTexture, &srcRect, &destination);
}

float Enemy::getY() {
	return yPos;
}

float Enemy::getX() {
	return xPos;
}

float Enemy::getWidth() {
	return enemyWidth;
}
float Enemy::getHeight() {
	return enemyHeight;
}

/*
Checks to see if the X and Y coordinates are in the enemy's hitbox bounds.
Useful for player or lazer collisions.

@param	x	The X coordinate
@param	y	The Y coordinate

@return	bool	Whether or not there is contact.
*/
bool Enemy::isInBounds(float x, float y) {
	// Check x axis.
	if (x <= xPos || x >= (xPos + enemyWidth))
		return false;
	// Then check the y axis.
	if (y <= yPos || y >= (yPos + enemyHeight))
		return false;

	enemyHealth -= 1;
	if (enemyHealth <= 0) {
		destroyed = true;
	}
	return true;
}

bool Enemy::isInBounds(SDL_FRect& hurtbox) {
	float hurtboxX1 = hurtbox.x;
	float hurtboxX2 = hurtbox.x + hurtbox.w;
	float hurtboxY1 = hurtbox.y;
	float hurtboxY2 = hurtbox.y + hurtbox.h;

	if ((xPos + enemyWidth) < hurtboxX1 || xPos > hurtboxX2)
		return false;
	if ((yPos + enemyHeight) < hurtboxY1 || yPos > hurtboxY2)
		return false;
	return true;
}

/*
Destroys the enemy, disabling visibility, attacks, hurtbox, etc. 
*/
void Enemy::destroyEnemy() {
	destroyed = true;
}

void Enemy::respawnEnemy() {

}

bool Enemy::isDestroyed() {
	return destroyed;
}

bool Enemy::dropHealerItem() {
	int rand = SDL_rand(chanceOfSpawningHealer);
	if (rand == 0)
		return true;
	return false;
}

bool Enemy::dropInvincibilityItem() {
	int rand = SDL_rand(chanceOfSpawningInvincibility);
	if (rand == 0) {
		return true;
	}
	return false;
}

void Enemy::setupEnemyData() {

}