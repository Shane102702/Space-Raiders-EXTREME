#ifndef PLAYER_H
#define PLAYER_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <string>
#include <SDL3/SDL_main.h>
#include <vector>
#include <ctime>

const Uint64 SECOND = 1000;

class Player {
private:
    SDL_Renderer* r = nullptr;
    SDL_Surface* bodySurface = nullptr;
    SDL_Texture* mTexture = nullptr;

    // Screen width;
    int width;
    int height;

    // Where the player is located on the screen.
    float xLocationOnScreen = 150;
    float yLocationOnScreen = 150;

    // The location of the part of the BMP sprite being used.
    float bmpX = 0;
    float bmpY = 2;

    float shipWidth = 31;
    float shipHeight = 32;
    float speed = 4.0f;

    bool running = true;
    bool shooting = false;
    // Booleans for movements.
    bool moveLeft = false;
    bool moveRight = false;
    bool moveDown = false;
    bool moveUp = false;

    bool isHurt = false;    // Boolean for when the player takes damage. 
    bool invincibilityStatus = false;

    SDL_FRect destination = { xLocationOnScreen, yLocationOnScreen, shipWidth, shipHeight };
    SDL_FRect srcRect = { bmpX, bmpY, shipWidth, shipHeight };

    // Create a hurtbox for the player.
    float hurtboxDimension = 24;   // The hurtbox is a rectangle.
    float hurtboxX = xLocationOnScreen + ((shipWidth - hurtboxDimension) / 2);  
    float hurtboxY = yLocationOnScreen + ((shipHeight - hurtboxDimension) / 2);
    SDL_FRect hurtbox = { hurtboxX, hurtboxY, hurtboxDimension, hurtboxDimension };

public:
	Player(SDL_Renderer* r, int width, int height);
    Player();
    void setClassParameters(SDL_Renderer* r, int width, int height);
	~Player();
    void render();
    void update();
    void input();
    void setupSceneData();
    bool isRunning();
    bool isShootingLazer();
    float getX();
    float getY();
    float getWidth();

    // Classes that are meant for Input handling.
    void setMoveUp(bool moveUp);
    void setMoveDown(bool moveDown);
    void setMoveLeft(bool moveLeft);
    void setMoveRight(bool moveRight);
    void setShooting(bool shooting);

    void updateHurtbox();
    SDL_FRect getPlayerHurtbox();
    void setPlayerHurtStatus(bool isHurt);
    void resetPlayer();

    // Invincibility status
    void setInvincible();
    bool getInvincibilityStatus();
    void handleInvincibilityTimeLimit(bool music);

};

#endif