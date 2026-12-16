#ifndef SOUND_MIXER_H
#define SOUND_MIXER_H

#define SDL_MAIN_HANDLED

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <unordered_map>

/*
Handles all the sound effects in the game.
*/
class SoundMixer {
private:
	MIX_Mixer *mixer = nullptr;
	MIX_Track *track = nullptr;
	MIX_Track* track2 = nullptr;
	MIX_Track* track3 = nullptr;
	MIX_Track* musicTrack = nullptr;
	MIX_Audio* music = nullptr;
	MIX_Audio* laserSound = nullptr;
	MIX_Audio* enemyShotSound = nullptr;
	MIX_Audio* healthPointGained = nullptr;
	MIX_Audio* criticalHealth = nullptr;
	MIX_Audio* pauseSound = nullptr;
	MIX_Audio* optionSelectionSound = nullptr;
	MIX_Audio* menuMusic = nullptr;
	MIX_Audio* invincibilityPowerUpMusic = nullptr;

	SDL_Renderer* r = nullptr;

	bool invincibility = false;
public:
	SoundMixer(SDL_Renderer* r);
	SoundMixer();
	~SoundMixer();
	void destroySoundMixer();
	void setClassParameters(SDL_Renderer* r);
	void setupSceneData();
	void loadSoundEffect(MIX_Audio*& audio, std::string filename);
	void playLazerSound();
	void playExplosionSound();
	void playHealthPointSound();
	void playCriticalHealthSound(bool isCritical);
	void playPauseSound();
	void playOptionSelectionSound();
	void pauseSoundEffects();
	void unpauseSoundEffects();

	void playMenuMusic();
	void stopMenuMusic();
	void playInvincibleMusic();

	bool invincibilityMusicStatus();
};


#endif