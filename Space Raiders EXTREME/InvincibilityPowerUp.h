#ifndef INVINCIBILITY_POWER_UP_H
#define INVINCIBILITY_POWER_UP_H

#include "Item.h"

/*
Class for the healing item, which restores health.
*/
class InvincibilityPowerUp : public Item {
private:

public:
	InvincibilityPowerUp();
	InvincibilityPowerUp(SDL_Renderer* r, float xPos, float yPos);
	~InvincibilityPowerUp();
	void setClassParameters(SDL_Renderer* r, float xPos, float yPos);
	void setupSceneData() override;
	void update() override;
	void render() override;

};

#endif