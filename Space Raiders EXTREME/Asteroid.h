#include "Enemy.h"

#ifndef ASTEROID_H
#define ASTEROID_H

class Asteroid : public Enemy {
private:
	float bmpSpriteVersion = 0;	// represents the first sprite. 
	const float DEFAULT_FALL_SPEED = 1.0f;
	static float fallSpeed;
	
public:
	Asteroid(SDL_Renderer* r);
	~Asteroid();
	void setupEnemyData() override;
	//void renderEnemy() override;
	void updateEnemy() override;

	float getY() override;
	float getX() override;

	float getWidth() override;
	float getHeight() override;
	static void updateSpeed();
	static void resetFallSpeed();
};

#endif