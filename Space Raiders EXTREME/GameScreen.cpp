#include "GameScreen.h"
#include "Menu.h"
#include "PauseScreen.h"

GameScreen::GameScreen(SDL_Renderer* mRenderer, const int& width, const int& height) {
    this->mRenderer = mRenderer;
    this->width = width;
    this->height = height;

    if (mRenderer == nullptr) {
        SDL_Log("Renderer failed to load in class GameScreen\n");
    }
    setupSceneData();
}

GameScreen::GameScreen() {
    this->mRenderer = NULL;
    pauseScreenPtr = NULL;
    gameMenuPtr = NULL;
    this->gameTime = 0;

}

GameScreen::~GameScreen() {
    mixer.destroySoundMixer();

    saveFile.saveGameBin(highScores, pointsCounter);

    // Free asteroid memory!
    for (auto& it : asteroids) {
        delete it;
        it = nullptr;
    }
    asteroids.clear();
    // Free healer memory!
    for (auto& it : healers) {
        delete it;
        it = nullptr;
    }
    healers.clear();
}

void GameScreen::setClassParameters(SDL_Renderer* mRenderer, const int& width, const int& height) {
    this->mRenderer = mRenderer;
    this->width = width;
    this->height = height;

    if (mRenderer == nullptr) {
        SDL_Log("Renderer failed to load in class GameScreen\n");
    }
    setupSceneData();
}

void GameScreen::setupSceneData() {
    player.setClassParameters(mRenderer, width, height);
    background.setClassParameters(mRenderer, static_cast<float>(width), static_cast<float>(height));
    newLaser.setClassParameters(mRenderer, player.getX(), player.getY());

    // Enemies
    sSystem.setClassParameters(mRenderer);

    healthBar.setClassParameters(mRenderer, health);
    points.setClassParameters(mRenderer, pointsCounter);
    inputs.setPlayer(player);
    mixer.setClassParameters(mRenderer);
    inputs.setSoundMixer(mixer);
    collisionHandler.setClassParameters(mRenderer);
    explosion.setRenderer(mRenderer);
    saveFile.loadFileBin(highScores);
}
void GameScreen::render() {
    SDL_SetRenderDrawColor(mRenderer, 0, 0, 0, 255);
    background.render();
    player.render();

    newLaser.render();
    for (auto& i : asteroids) {
        i->renderEnemy();
    }
    sSystem.renderEnemy();
    for (auto& i : healers) {
        i->render();
    }
    if (star != nullptr)
        star->render();
    explosion.render();

    // Renders the pause menu.
    if (inputs.getPauseStatus()) {
        pauseScreenPtr->setMenuRunningStatus(true);
        mixer.pauseSoundEffects();
    }
    else {
        pauseScreenPtr->setMenuRunningStatus(false);
        mixer.unpauseSoundEffects();
    }

    if (pauseScreenPtr->isRunning()) {
        pauseScreenPtr->render();
        return;
    }

    healthBar.render();
    points.render();
}

void GameScreen::update(bool& running) {
    this->running = running;

    if (pauseScreenPtr->isRunning()) {
        pauseScreenPtr->setSoundMixer(mixer);
        pauseScreenPtr->update();
    }
    //running = inputs.getRunning();

    if (inputs.getPauseStatus())
        return;

    points.update(pointsCounter);
    background.update();
    player.update();
    // Allows for the creation of lasers whenever the player shoots.
    if (player.isShootingLazer()) {
        if (newLaser.laserDestroyedStatus()) {
            newLaser.resetLaser(player.getX() + (player.getWidth() / 2),
                player.getY());
            mixer.playLazerSound();
        }
    }
    // NEW LASER ASTEROID COLLISION HANDLER
    newLaser.update();
    if (newLaser.checkPassedMaxDistance())
        newLaser.destroyLaser();
    handleCollisions();

    if (!sSystem.isDestroyed())
        sSystem.updateEnemy(player);

    // Limit the time the star power up works. 
    player.handleInvincibilityTimeLimit(mixer.invincibilityMusicStatus());
    if (player.getInvincibilityStatus()) {
        if (!pauseScreenPtr->isRunning())
            player.handleInvincibilityTimeLimit(gameTime);
    }

    explosion.update();

    // For when the player dies.
    if (health <= 0) {
        resetGame();
    }
    else if (health > 2)
        mixer.playCriticalHealthSound(false);

    healthBar.update(health);
}

void GameScreen::handleCollisions() {
    // Handle laser action with group of asteroids!
    collisionHandler.handleLaserAsteroidCollisions(newLaser, asteroids, pointsCounter,
        mixer, explosion, healers);
    // Laser action with solar system.
    collisionHandler.handleSolarSystemLaserCollisions(newLaser, sSystem, pointsCounter,
        mixer, explosion, healers, star);
    // Handles collision between the player and asteroids. 
    collisionHandler.handleAsteroidsCollisions(player, asteroids, health,
        mixer, explosion, invincibilityFrames, pointsCounter);
    // Handles collision between the player and solar system enemy.
    collisionHandler.handleSolarSystemCollisions(player, sSystem,
        health, mixer, invincibilityFrames, pointsCounter, explosion);
    // This handles healer item collisions with the player.
    collisionHandler.handleHealerCollisions(player, health, mixer, healers);

    SDL_FRect playerHurtbox = player.getPlayerHurtbox();

    // Handles the star power up.
    if (star != nullptr) {
        star->update();
        if (star->isInBounds(playerHurtbox)) {
            player.setInvincible();
            mixer.playInvincibleMusic();
            delete star;
            star = nullptr;
        }
    }
}
void GameScreen::input() {
    if (pauseScreenPtr->isRunning()) {
        pauseScreenPtr->input();
        // Give up pauseScreenPtr's inputs if it is not running.
        if (!pauseScreenPtr->isRunning()) {
            inputs.setPauseStatus(false);   // Disables pause status in player's inputs.
        }
        return;
    }
    if (gameMenuRunning) {
        inputs.input();
        return;
    }
}

/*
    Adds an asteroid based on random time intervals.

    @param  time    The time intervals that determine when to add asteroids.
    */
void GameScreen::addEnemies(Uint64 time) {
    Uint64 second = 1000;
    if (inputs.getPauseStatus()) {
        return;
    }
    // Roughly every second, a new asteroid forms!
    if ((time % second) <= 20) {
        asteroids.push_back(new Asteroid(mRenderer));
    }
    if (time % (30 * second) <= 20) {
        if (sSystem.isDestroyed()) {
            // Respawn enemy.
            sSystem.respawnEnemy();
        }
        for (auto& asteroid : asteroids) {
            asteroid->updateSpeed();
            break;  // Breaks, since updateSpeed is a static function.
        }
    }
}

void GameScreen::handleInvincibilityFrames() {
    // Handle invincibility frames. 
    if (invincibilityFrames && invulnerabilityTimer == 0) {
        invulnerabilityTimer = SDL_GetTicks() + INV_FRAMES_DURATION;
    }
    if (SDL_GetTicks() >= invulnerabilityTimer) {
        invulnerabilityTimer = 0;
        invincibilityFrames = 0;
    }
}

void GameScreen::setMenuRunningStatus(bool gameMenuRunning) {
    this->gameMenuRunning = gameMenuRunning;
}

/*
Returns whether the gameplay menu is running.

@return gameMenuRunning     The game menu running status.
*/
bool GameScreen::isRunning() {
    return gameMenuRunning;
}

void GameScreen::setScreens(PauseScreen& pauseScreen, Menu& gameMenu) {
    this->pauseScreenPtr = &pauseScreen;
    this->gameMenuPtr = &gameMenu;
}

/*
Resets the entire game.
*/
void GameScreen::resetGame() {
    // Save data.
    saveFile.saveGameBin(highScores, pointsCounter);
    
    pointsCounter = 0;
    health = 10.0f;

    healthBar.update(health);
    sSystem.destroyEnemy();

    // Free asteroid memory!
    for (auto& it : asteroids) {
        delete it;
        it = nullptr;
    }
    asteroids.clear();
    // Free healer memory!
    for (auto& it : healers) {
        delete it;
        it = nullptr;
    }
    healers.clear();
    // Reset player position.
    player.resetPlayer();
    pauseScreenPtr->setMenuRunningStatus(false);

    // Adds temporary asteroid just to reset speed with static function.
    asteroids.push_back(new Asteroid(mRenderer));
    asteroids.front()->resetFallSpeed();
    asteroids.pop_back();
}

void GameScreen::passInTime(Uint64& time) {
    gameTime = time;
}