#include "SolarSystem.h"
#include <cmath>

/*
The planets are meant to protect the enemy.
*/
SolarSystem::SolarSystem(SDL_Renderer* r) : Enemy(r) {
	ticks = 0;
	this->r = r;
	if (r == nullptr) {
		SDL_Log("The renderer for class Asteroid failed to load.\n");
	}
	std::string fileName = "Bitmaps\\Enemy_Sprites\\solar_system\\solar_system_single_body.bmp";
	fileName = SDL_GetBasePath() + fileName;
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The SolarSystem's body surface could not be found.\n");
		return;
	}
	setupEnemyData();
}

SolarSystem::SolarSystem() : Enemy(){
	ticks = 0;
}

SolarSystem::~SolarSystem() {
	SDL_DestroyTexture(mTexture);
}

void SolarSystem::setClassParameters(SDL_Renderer* r) {
	this->r = r;
	if (r == nullptr) {
		SDL_Log("The renderer for class Asteroid failed to load.\n");
	}
	std::string fileName = "Bitmaps\\Enemy_Sprites\\solar_system\\solar_system_single_body.bmp";
	bodySurface = SDL_LoadBMP(fileName.c_str());
	if (bodySurface == nullptr) {
		SDL_Log("The SolarSystem's body surface could not be found.\n");
		return;
	}
	setupEnemyData();
}

void SolarSystem::setupEnemyData() {
	// Get format details.
	const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
	// Get color palette.
	SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);
	Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
	SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

	enemyHealth = SOLAR_SYSTEM_MAX_HEALTH;	// The enemy's health.
	
	xPos = -100.0f;
	yPos = -100.0f;

	// Set enemy width and height
	enemyWidth = 24.0f;
	enemyHeight = 24.0f;

	destination = { xPos, yPos, enemyWidth, enemyHeight };

	// For all the subplanets.
	for (int i = 0; i < 6; i++) {
		//planets.push_back(new Planet(r, i));
		planets.push_back(Planet(r, i));
	}
	for (auto& planet : planets) {
		planet.setRenderer(r);
		planet.respawn();
	}

    chanceOfSpawningHealer = 1;	// Guarantees a healer item is dropped.
	chanceOfSpawningInvincibility = 3;

	bmpX = 0.0f;
	bmpY = 0.0f;

	// Setting the default BMP sprite to use.
	srcRect = { bmpX, bmpY, enemyWidth, enemyHeight };
	mTexture = SDL_CreateTextureFromSurface(r, bodySurface);

	SDL_DestroySurface(bodySurface);
	SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
}
void SolarSystem::renderEnemy() {
	if (destroyed)
		return;	// Prevents rendering if the enemy is already destroyed.

	if (isHurt) {
		SDL_SetTextureColorMod(mTexture, 0xFF, 0x00, 0x00);
		isHurt = false;
	}
	else {
		SDL_SetTextureColorMod(mTexture, 0xFF, 0xFF, 0xFF);
	}
	SDL_RenderTexture(r, mTexture, &srcRect, &destination);
	for (auto& planet : planets){
		planet.renderEnemy();
	}
}
void SolarSystem::updateEnemy() {
	destination.x = xPos; 
	destination.y = yPos;

	for (auto& planet : planets) {
		planet.updateCoordinates(xPos + (enemyWidth / 2.0f), yPos + (enemyHeight / 2.0f));
	}
}

/*
Allows the enemy to track the player based on its movements, and do attacks.

@param	player	The player object.
*/
void SolarSystem::updateEnemy(Player& player) {
	// make the enemy go faster when there are no planets left! More hostile!
	if (numSurvivingPlanets <= 0)
		enemySpeed = 2.0f;

	// X position tracking.
	if (player.getX() < xPos - 1.0f)
		xPos -= 1.0f * enemySpeed;
	else if (player.getX() > xPos + 1.0f)
		xPos += 1.0f * enemySpeed;

	// Y position tracking
	if (player.getY() < yPos - 1.0f)
		yPos -= 1.0f * enemySpeed;
	else if (player.getY() > yPos + 1.0f)
		yPos += 1.0f * enemySpeed;

	destination.x = xPos;
	destination.y = yPos;

	for (auto& planet : planets){
		planet.updateCoordinates(xPos + (enemyWidth / 2.0f), yPos + (enemyHeight / 2.0f));
	}
}

void SolarSystem::setTimeSeconds(Uint64 ticks) {
	this->ticks = ticks;

	for (auto& planet : planets) {
		planet.setTimeSeconds(ticks);
	}
}

/*
For both the solar system and its plants. 
*/
bool SolarSystem::isInBounds(float x, float y) {
	for (auto& planet : planets) {
		if (!planet.isDestroyed()) {
			if (planet.isInBounds(x, y)) {
				planet.destroyPlanet();
			}
		}
	}

	numSurvivingPlanets = 6;
	for (auto& planet : planets) {
		if (planet.isDestroyed()) {
			numSurvivingPlanets--;
		}
	}
	if (numSurvivingPlanets <= 0)
		knockback();

	// Check x axis.
	if (x <= xPos || x >= (xPos + enemyWidth))
		return false;
	// Then check the y axis.
	if (y <= yPos || y >= (yPos + enemyHeight))
		return false;

	if (numSurvivingPlanets <= 0){
		if (isHurt)
			isHurt = false;
		else
			isHurt = true;
		enemyHealth -= 1;
		accelerationRate = 4.0f;	// Resets the acceleration rate when hit.
	}
	if (enemyHealth <= 0) {
		destroyed = true;
	}
	
	return true;
}

/*
Prevents the compiler from complaining! :(
*/
bool SolarSystem::isInBounds(SDL_FRect& hurtbox) {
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
Responsible for handling knockback from lasers shot at the enemy. 
*/
void SolarSystem::knockback() {
	if (accelerationRate <= 0)
		return;
	yPos -= accelerationRate;
	destination.y -= yPos;
	accelerationRate--;
}

void SolarSystem::respawnEnemy() {
	// Respawns the enemy off the screen. 
	destroyed = false;

	xPos = -100.0f;
	yPos = -100.0f;

	enemySpeed = 1.0f;
	enemyHealth = SOLAR_SYSTEM_MAX_HEALTH;

	numSurvivingPlanets = 6;
	for (auto& planet : planets) {
		planet.respawn();
	}
}