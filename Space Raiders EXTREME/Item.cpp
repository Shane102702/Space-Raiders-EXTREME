#include "Item.h"

Item::Item() {

}

Item::Item(SDL_Renderer* r, float xPos, float yPos) {
	this->r = r;
	this->xPos = xPos;
	this->yPos = yPos;
}
Item::~Item() {

}
void Item::setupSceneData() {

}
void Item::update() {

}
void Item::render() {

}
void Item::function() {

}

bool Item::isInBounds(float x, float y) {
	// Check x axis.
	if (x <= xPos || x >= (xPos + width))
		return false;
	// Then check the y axis.
	if (y <= yPos || y >= (yPos + width))
		return false;
	return true;
}

/*
Checks if there is any overlap 
*/
bool Item::isInBounds(SDL_FRect& playerHurtbox) {
	float hurtboxX1 = playerHurtbox.x;
	float hurtboxX2 = playerHurtbox.x + playerHurtbox.w;
	float hurtboxY1 = playerHurtbox.y;
	float hurtboxY2 = playerHurtbox.y + playerHurtbox.h;

	if (xPos < hurtboxX1 || xPos > hurtboxX2)
		return false;
	if (yPos < hurtboxY1 || yPos > hurtboxY2)
		return false;
	return true;
}

void Item::setPosition(float xPos, float yPos) {
	this->xPos = xPos;
	this->yPos = yPos;
}