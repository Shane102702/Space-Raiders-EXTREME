#include "CollisionHandler.h"

CollisionHandler::CollisionHandler(SDL_Renderer* renderer) {
	this->renderer = renderer;
}

CollisionHandler::CollisionHandler() {

}
CollisionHandler::~CollisionHandler() {

}

void CollisionHandler::setClassParameters(SDL_Renderer* renderer) {
    this->renderer = renderer;
}
/*
Handles asteroid collisions with the player.
Purpose is meant to reduce code in main.cpp file.

@param  player          The player object.
@param  asteroids       The list of the asteroids. 
@param  playerHurtbox   The player's hurtbox being passed in.
@param  health          The player's health.
@param  mixer           The sound mixer, responsible for handling sound effects.
@param  explosion       The explosion that is rendered during collisions. 

*/
void CollisionHandler::handleAsteroidsCollisions(
	Player& player, 
	std::list<Asteroid*>& asteroids,
    float& health,
    SoundMixer& mixer,
    Explosion& explosion,
    bool& invincibilityFrames, 
    int& points
) {

	// The start of the function.
    this->player = &player;
    this->asteroids = asteroids;
    this->health = health;
    this->mixer = &mixer;
    this->explosion = &explosion;
    this->invincibilityFrames = invincibilityFrames;
    this->points = points;

    for (auto it = asteroids.begin(); it != asteroids.end();) {
        (*it)->updateEnemy();
        if ((*it)->getY() > HEIGHT) {
            delete* it;
            it = asteroids.erase(it);
        }
        else
            ++it;
    }
    for (auto it = asteroids.begin(); it != asteroids.end();) {
        // Handle player contact with asteroids!
        SDL_FRect hurtbox = player.getPlayerHurtbox();
        if ((*it)->isInBounds(hurtbox)) {
            if (!invincibilityFrames && !player.getInvincibilityStatus()) {
                if (!player.getInvincibilityStatus())
                    health -= 3;
            }
            else if (player.getInvincibilityStatus())
                points += 100;
            else {
                return; // Makes it where no explosions happen if you have invincibility frames. 
            }
            player.setPlayerHurtStatus(true);
            mixer.playExplosionSound();
            invincibilityFrames = true;
            if (health <= 2) {
                mixer.playCriticalHealthSound(true);
            }
            if (explosion.isFinished() && *it != nullptr)
                explosion.respawnExplosion((*it)->getX(), (*it)->getY());
            delete* it;

            it = asteroids.erase(it);
        }
        else {
            ++it;
        }
    }
}

void CollisionHandler::handleLaserAsteroidCollisions(PlayerLazer& laser, std::list<Asteroid*>& asteroids,
    int& points, SoundMixer& mixer, Explosion& explosion, std::list<Healer*>& healers) {
    
    this->laser = laser;
    this->asteroids = asteroids;
    this->points = points;
    this->mixer = &mixer;
    this->explosion = &explosion;
    this->healers = healers;

    if (laser.laserDestroyedStatus())
        return;

    // Handle lazer action with group of asteroids!
    for (auto it = asteroids.begin(); it != asteroids.end();) {
        float x = 0.0f;
        float y = 0.0f;
        if (!laser.laserDestroyedStatus()) {
            x = laser.getX();
            y = laser.getY();
        }
        if ((*it) != nullptr && (*it)->isInBounds(x, y)) {
            points += 100;   // Add the points.
            if (explosion.isFinished()) {
                explosion.respawnExplosion((*it)->getX(), (*it)->getY());
                mixer.playExplosionSound();
            }
            if ((*it)->dropHealerItem()) {
                healers.push_back(new Healer(renderer,
                    (*it)->getX() + ((*it)->getWidth() / 2),
                    (*it)->getY() + ((*it)->getHeight() / 2)));

            }
            delete* it;
            it = asteroids.erase(it);

            laser.destroyLaser();
        }
        else {
            ++it;
        }
    }
}

void CollisionHandler::handleSolarSystemCollisions(Player& player, SolarSystem& sSystem, float& health,
    SoundMixer& mixer, bool& invincibilityFrames, int& points, Explosion& explosion) {
    this->player = &player;
    this->sSystem = sSystem;
    this->health = health;
    this->mixer = &mixer;
    this->invincibilityFrames = invincibilityFrames;
    this->points = points;
    this->explosion = &explosion;

    if (sSystem.isDestroyed()) return;

    SDL_FRect playerHurtbox = player.getPlayerHurtbox();

    if (sSystem.isInBounds(playerHurtbox)) {
        if (player.getInvincibilityStatus()) {
            // Do damage to enemies!
            sSystem.destroyEnemy();
            points += 2000;
            if (explosion.isFinished()) {
                explosion.respawnExplosion(sSystem.getX(), sSystem.getY());
                mixer.playExplosionSound();
            }
        }
        else {
            player.setPlayerHurtStatus(true);
            if (!invincibilityFrames)
                health -= 1;
            invincibilityFrames = true;
        }
    }
}

void CollisionHandler::handleSolarSystemLaserCollisions(PlayerLazer& laser, SolarSystem& sSystem, int& points, 
    SoundMixer& mixer, Explosion& explosion, std::list<Healer*>& healers, InvincibilityPowerUp*& star) {
    this->laser = laser;
    this->sSystem = sSystem;
    this->points = points;
    this->mixer = &mixer;
    this->explosion = &explosion;
    this->healers = healers;
    this->star = star;

    // Make sure it only works if both the laser and solar system are created. 
    if (laser.laserDestroyedStatus())
        return;
    if (sSystem.isDestroyed())
        return;

    float x = laser.getX();
    float y = laser.getY();
    if (sSystem.isInBounds(x, y)) {
        laser.destroyLaser();
        if (!sSystem.isDestroyed())
            return;
        points += 2000;   // Add the points.

        if (explosion.isFinished()) {
            explosion.respawnExplosion(sSystem.getX(), sSystem.getY());
            mixer.playExplosionSound();
        }
        // Handles the healer items.
        if (sSystem.dropHealerItem()) {
            healers.push_back(new Healer(renderer,
                (sSystem.getX() + sSystem.getWidth() / 2),
                sSystem.getY() + sSystem.getHeight() / 2));
        }
        if (sSystem.dropInvincibilityItem()) {
            star = new InvincibilityPowerUp(renderer, 
                (sSystem.getX() + sSystem.getWidth() / 2), 
                (sSystem.getY() + sSystem.getHeight() / 2));
        }
    }
}


void CollisionHandler::handleHealerCollisions(Player& player, float& health, SoundMixer& mixer, std::list<Healer*>& healers) {
    this->player = &player;
    this->health = health;
    this->mixer = &mixer;
    this->healers = healers;
    
    playerHurtbox = player.getPlayerHurtbox();
    
    for (auto it = healers.begin(); it != healers.end();) {
        (*it)->update();
        if ((*it)->isInBounds(playerHurtbox)) {
            mixer.playHealthPointSound();
            (*it)->healPlayer(health, playerHurtbox);
            delete* it;
            it = healers.erase(it);
        }
        else {
            ++it;
        }
    }
}