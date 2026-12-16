#include "InputHandler.h"

InputHandler::InputHandler() {
	mixer = NULL;
}

InputHandler::~InputHandler() {

}

void InputHandler::input() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		float xMouse, yMouse;
		SDL_MouseButtonFlags mouse = SDL_GetMouseState(&xMouse, &yMouse);
		// Responsible for quitting out of the game.
		if (event.type == SDL_EVENT_QUIT)
			running = false;
		// Renders the player.
		if (player != nullptr) {	
			if (event.type == SDL_EVENT_KEY_DOWN) {
				switch (event.key.scancode) {
				case SDL_SCANCODE_A: player->setMoveLeft(true); break;
				case SDL_SCANCODE_D: player->setMoveRight(true); break;
				case SDL_SCANCODE_S: player->setMoveDown(true); break;
				case SDL_SCANCODE_W: player->setMoveUp(true); break;
				case SDL_SCANCODE_ESCAPE: 
					std::cout << "Escape key hit!\n";
					if (fullScreen == false)	
						fullScreen = true;
					else
						fullScreen = false;
					break;
				case SDL_SCANCODE_SPACE:
					// Handle the lazer shooting.
					shooting = true;
					player->setShooting(true);

					break;
				case SDL_SCANCODE_RETURN:
					if (mixer != nullptr)
						mixer->playPauseSound();
					// Handles pausing.
					if (pause)
						pause = false;
					else
						pause = true;
					return;
				default: break;
				}
			}
			else if (event.type == SDL_EVENT_KEY_UP) {
				switch (event.key.scancode) {
				case SDL_SCANCODE_A: player->setMoveLeft(false); break;
				case SDL_SCANCODE_D: player->setMoveRight(false); break;
				case SDL_SCANCODE_S: player->setMoveDown(false); break;
				case SDL_SCANCODE_W: player->setMoveUp(false); break;
				default: break;
				}
			}
		}
	}
}

/*
Inserts the allocated player object.
*/
void InputHandler::setPlayer(Player& player) {
	this->player = &player;
}

void InputHandler::setRunningStatus(bool& running) {
	this->running = &running;
}

bool InputHandler::getRunning() {
	return running;
}

bool InputHandler::getPauseStatus(){
	return pause;
}

void InputHandler::setPauseStatus(bool pause) {
	this->pause = pause;
}

void InputHandler::setSoundMixer(SoundMixer& m) {
	this->mixer = &m;
}

bool InputHandler::getFullScreenStatus() {
	return fullScreen;
}