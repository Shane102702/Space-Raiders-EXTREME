#include <list>

#include "Enemy.h"
#include "Player.h"

#ifndef SOLAR_SYSTEM_H
#define SOLAR_SYSTEM_H

class Planet : public Enemy {
private:
	float distanceFromSystem = 24.0f;	// How far the planet is away from the center of the enemy.
	float initialLocation = 0.0f;
	float quarterDistance = 1.05f;	// 1.57 per quarter.
	int positionInOrbit = 0;
	Uint64 ticks = 0;

public:
	Planet(SDL_Renderer* r, int positionInOrbit) : Enemy(r) {
		this->r = r;
		this->positionInOrbit = positionInOrbit;
		if (r == nullptr) {
			SDL_Log("Could not load renderer in class Planet.\n");
		}
		std::string fileName = "Bitmaps\\Enemy_Sprites\\solar_system\\red_planet.bmp";
		fileName = SDL_GetBasePath() + fileName;
		bodySurface = SDL_LoadBMP(fileName.c_str());
		if (bodySurface == nullptr) {
			SDL_Log("The Planet's body surface could not be found.\n");
			return;
		}
		setupEnemyData();

		initialLocation = initialLocation + (quarterDistance * positionInOrbit);
	}
	~Planet() {
		SDL_DestroyTexture(mTexture);
	}

	void setRenderer(SDL_Renderer* r) {
		this->r = r;
		if (r == nullptr) {
			SDL_Log("Could not load renderer in class Planet.\n");
		}
		std::string fileName = "Bitmaps\\Enemy_Sprites\\solar_system\\red_planet.bmp";
		bodySurface = SDL_LoadBMP(fileName.c_str());
		if (bodySurface == nullptr) {
			SDL_Log("The SolarSystem's body surface could not be found.\n");
			return;
		}
		setupEnemyData();
	}

	void setupEnemyData() override {
		// Get format details.
		const SDL_PixelFormatDetails* details = SDL_GetPixelFormatDetails(bodySurface->format);
		// Get color palette.
		SDL_Palette* palette = SDL_GetSurfacePalette(bodySurface);
		Uint32 colorKey = SDL_MapRGB(details, palette, 0x00, 0x00, 0x00);
		SDL_SetSurfaceColorKey(bodySurface, true, colorKey);

		enemyWidth = 10.0f;
		enemyHeight = 10.0f;

		// To keep the enemy off screen when it spawns.
		xPos = -100.0f;
		yPos = -100.0f;

		destination = { xPos, yPos, enemyWidth, enemyHeight };
		bmpX = 0.0f;
		bmpY = 0.0f;

		destroyed = false;

		// Setting the default BMP sprite to use.
		srcRect = { bmpX, bmpY, enemyWidth, enemyHeight };
		mTexture = SDL_CreateTextureFromSurface(r, bodySurface);

		SDL_DestroySurface(bodySurface);
		SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
	}
	void renderEnemy() override {
		if (destroyed)	return;	// Stops the planet from rendering if destroyed. 
		SDL_RenderTexture(r, mTexture, &srcRect, &destination);

	}
	void updateEnemy() override {

	}

	/*
	Updates the coordinates of the planet based on where the enemy is. 
	*/
	void updateCoordinates(float enemyXPos, float enemyYPos) {
		initialLocation += 0.1f;
		float sinVal = sinf(initialLocation);
		float cosVal = cosf(initialLocation);
		if (sinVal == 0.0f) {
			SDL_Delay(1000);
		}

		xPos = (enemyXPos + (sinVal * distanceFromSystem));
		yPos = (enemyYPos + (cosVal * distanceFromSystem));

		destination.x = xPos - (enemyWidth / 2);
		destination.y = yPos - (enemyWidth / 2);
	}

	void setTimeSeconds(Uint64 ticks) {
		this->ticks = ticks;
	}

	void respawn() {
		this->destroyed = false;
	}

	void destroyPlanet() {
		this->destroyed = true;
	}
};

/*
Class for the Solar System enemy
The enemy has two or three "planets" orbiting around it, protecting it from player's damage.
*/
class SolarSystem : public Enemy {
private:
	std::vector<Planet> planets;
	float accelerationRate = 6.0f;	// The initial acceleration of knockback.
	Uint64 ticks;

	float SOLAR_SYSTEM_MAX_HEALTH = 5;
	int numSurvivingPlanets = 6;	// Number of planets that are survived. 

	void knockback();
public:
	SolarSystem(SDL_Renderer* r);
	SolarSystem();
	~SolarSystem();
	void setClassParameters(SDL_Renderer* r);
	void setupEnemyData() override;
	void renderEnemy() override;
	void updateEnemy() override;
	void updateEnemy(Player& player);
	void setTimeSeconds(Uint64 ticks);

	bool isInBounds(float x, float y) override;
	bool isInBounds(SDL_FRect& hurtbox) override;

	void respawnEnemy() override;
};

#endif