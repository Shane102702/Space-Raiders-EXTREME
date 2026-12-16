#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <unordered_map>

#include "Player.h"
#include "SoundMixer.h"

class InputHandler {
private:
	bool running = true;
	Player* player = nullptr;
	bool moveLeft = false;
	bool moveRight = false;
	bool moveDown = false;
	bool moveUp = false;
	bool shooting = false;
	bool pause = false;
	bool fullScreen = false;
	SoundMixer* mixer;

public:
	InputHandler();
	~InputHandler();
	void input();
	void setPlayer(Player& player);
	void setRunningStatus(bool& running);
	void setPauseStatus(bool pause);
	bool getRunning();
	bool getPauseStatus();
	void setSoundMixer(SoundMixer& m);
	bool getFullScreenStatus();
};

#endif