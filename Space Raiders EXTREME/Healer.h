#ifndef HEALER_H
#define HEALER_H

#include "Item.h"

/*
Class for the healing item, which restores health.
*/
class Healer : public Item {
private:
	const int MAX_HEALTH = 10;
public:
	Healer(SDL_Renderer* r, float xPos, float yPos);
	~Healer();
	void setupSceneData() override;
	void update() override;
	void render() override;
	void healPlayer(float& playerHealth, float x, float y);
	void healPlayer(float& playerHealth, SDL_FRect& hurtbox);

};

#endif