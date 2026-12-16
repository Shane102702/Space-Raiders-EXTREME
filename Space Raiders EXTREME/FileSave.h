#ifndef FILE_SAVE_H
#define FILE_SAVE_H

#define SDL_MAIN_HANDLED

#include <SDL3/SDL.h>
#include <string>
#include <SDL3/SDL_main.h>
#include <vector>
#include <fstream>
#include "iostream"


class FileSave {
private:
	const char* path = "scores.bin";
	int score = 0;
	std::vector<int> scores;	// Saves the top 5 highest scores of the player.

public:
	FileSave();
	~FileSave();

	void saveGameBin(std::vector<int>& scores, int score);
	void loadFileBin(std::vector<int>& scores);
};

#endif