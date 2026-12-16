#ifndef COLLISION_HANDLER_H
#define COLLISION_HANDLER_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>

#include <string>
#include <SDL3/SDL_main.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <cassert>
#include <vector>
#include <list>

#include "Explosion.h"
#include "Player.h"
#include "Asteroid.h"
#include "SolarSystem.h"
#include "Explosion.h"
#include "SoundMixer.h"
#include "PlayerLazer.h"
#include "Healer.h"
#include "InvincibilityPowerUp.h"

/*
Purpose is to implement collision when enemies and player make contact. 
May also create a separate function for laser collision. 
Meant to reduce the amount of code in the main class. 

*/
class CollisionHandler {
private:
	SDL_Renderer* renderer = nullptr;
	Player* player = nullptr;
	PlayerLazer laser;

	const int WIDTH = 256;
	const int HEIGHT = 224;
	float health{ 1 };
	int points{ 0 };

	SDL_FRect playerHurtbox;
	Explosion* explosion = nullptr;
	// Enemies
	SolarSystem sSystem;
	std::list<Asteroid*> asteroids;
	std::list<Healer*> healers;
	InvincibilityPowerUp* star = nullptr;

	SoundMixer* mixer = nullptr;
	bool invincibilityFrames = false;
	
public:
	CollisionHandler(SDL_Renderer* renderer);
	CollisionHandler();
	~CollisionHandler();
	void setClassParameters(SDL_Renderer* renderer);
	// For the asteroids.
	void handleAsteroidsCollisions(Player& player, std::list<Asteroid*>& asteroids, float& health,
		SoundMixer& mixer, Explosion& explosion, bool& invincibilityFrames, int& points);

	void handleLaserAsteroidCollisions(PlayerLazer& laser, std::list<Asteroid*>& asteroids,
		int& points, SoundMixer& mixer, Explosion& explosion, std::list<Healer*>& healers);

	// For the solar system enemy.
	void handleSolarSystemCollisions(Player& player, SolarSystem& sSystem, float& health, 
		SoundMixer& mixer, bool& invincibilityFrames, int& points, Explosion& explosion);

	void handleSolarSystemLaserCollisions(PlayerLazer& laser, SolarSystem& sSystem, int& points, 
		SoundMixer& mixer, Explosion& explosion, std::list<Healer*>& healers, InvincibilityPowerUp*& star);

	void handleHealerCollisions(Player& player, float& health, SoundMixer& mixer, std::list<Healer*>& healers);


};

#endif