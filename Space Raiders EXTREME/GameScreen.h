#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <vector>

#include "Player.h"
#include "PlayerLazer.h"
#include "SpaceBackground.h"
#include "SolarSystem.h"
#include "Asteroid.h"
#include "Explosion.h"
#include "HealthBar.h"
#include "DisplayPoints.h"
#include "FileSave.h"
#include "Healer.h"
#include "InvincibilityPowerUp.h"
#include "InputHandler.h"
#include "SoundMixer.h"
#include "CollisionHandler.h"

class Menu;
class PauseScreen;

/*
The screen for the actual game during gameplay.

*/
class GameScreen {
private:
    SDL_Renderer* mRenderer;
    int height = 0;
    int width = 0;
    bool running = true;
    bool gameMenuRunning = false;    // Determines whether the game menu is running.

    Player player;
    PlayerLazer newLaser;
    SpaceBackground background;

    SolarSystem sSystem;
    std::list<Asteroid*> asteroids;
    Explosion explosion;

    // Player status.
    HealthBar healthBar;
    DisplayPoints points;
    FileSave saveFile;

    std::list<Healer*> healers;
    InvincibilityPowerUp* star = nullptr;
    InputHandler inputs;
    SoundMixer mixer;
    CollisionHandler collisionHandler;

    float health = 10.0f;
    int pointsCounter = 0;  // Counts the number of points earned per round.
    std::vector<int> highScores{ 0, 0, 0, 0, 0 };

    // For invincibility frames
    bool invincibilityFrames = false;    // When a player gets hit, temporary invincibility frames.
    const Uint32 INV_FRAMES_DURATION = 1000;    // One second. 
    Uint64 invulnerabilityTimer = 0;
    Uint64 gameTime = 0;

    Menu* gameMenuPtr = NULL;
    PauseScreen* pauseScreenPtr = NULL;

    void handleCollisions();
    
public:
	GameScreen(SDL_Renderer* mRenderer, const int& width, const int& height);
    GameScreen();
	~GameScreen();
    void setClassParameters(SDL_Renderer* mRenderer, const int& width, const int& height);
	void setupSceneData();
	void render();
	void update(bool& running);
	void input();
    void addEnemies(Uint64 time);
    void handleInvincibilityFrames();
    void setMenuRunningStatus(bool gameMenuRunning);
    void setScreens(PauseScreen& pauseScreen, Menu& gameMenu);
    bool isRunning();
    void resetGame();
    void passInTime(Uint64& time);
};

#endif