#include "FileSave.h"

FileSave::FileSave() {

}

FileSave::~FileSave() {

}

void FileSave::saveGameBin(std::vector<int>& scores, int score) {
	int i = 0;
	while (i < scores.size()) {
		if (scores[i] > score) {
			break;
		}
		i++;
	}

	if (score >= scores[0]) {
		scores.insert(scores.begin() + i, score);
		scores.erase(scores.begin());
	}

	for (int i = 0; i < scores.size(); i++) {
		SDL_Log("%i\n", scores[i]);
	}

	std::ofstream file(path, std::ios::binary);
	size_t size = scores.size();
	file.write(reinterpret_cast<const char*>(&size), sizeof(size));
	file.write(reinterpret_cast<const char*>(scores.data()), size * sizeof(int));

	file.close();
}

void FileSave::loadFileBin(std::vector<int>& scores) {
	std::ifstream file(path, std::ios::binary);
	size_t size = 0;
	file.read(reinterpret_cast<char*>(&size), sizeof(size));
	scores.resize(size);
	file.read(reinterpret_cast<char*>(scores.data()), size * sizeof(int));

	file.close();
}