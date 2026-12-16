#ifndef ENEMY_H
#define ENEMY_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>
#include <string>

/*
* Interface for enemy classes. There are different types of enemies!
* 
* 
*/
class Enemy {
protected:
	SDL_Renderer* r = nullptr;
	SDL_Surface* bodySurface = nullptr;
	SDL_Texture* mTexture = nullptr;

	SDL_FRect srcRect = { 0.0f, 0.0f, 0.0f, 0.0f };
	SDL_FRect destination = { 0.0f, 0.0f, 0.0f, 0.0f };
	
	// For the bitmap
	float bmpX = 0.0f;
	float bmpY = 0.0f;

	// For enemy coordinates.
	float xPos = 0.0f;
	float yPos = 0.0f;
	float enemyWidth = 0.0f;
	float enemyHeight = 0.0f;

	Sint32 chanceOfSpawningHealer = 0;
	Sint32 chanceOfSpawningInvincibility = 0;

	bool destroyed = false;
	bool isHurt = false;
	float enemyHealth = 1;	// Enemy health is 1 by default. 
	float enemySpeed = 1.0f;

public:
	Enemy(SDL_Renderer* r);
	Enemy();	// Default constructor.
	~Enemy();
	virtual void renderEnemy();
	virtual void updateEnemy() = 0;
	virtual void setupEnemyData();
	virtual float getY();
	virtual float getX();
	virtual float getWidth();
	virtual float getHeight();
	void destroyEnemy();
	virtual void respawnEnemy();

	virtual bool isInBounds(float x, float y);
	virtual bool isInBounds(SDL_FRect& hurtbox);
	bool isDestroyed();
	bool dropHealerItem();
	bool dropInvincibilityItem();

};

#endif