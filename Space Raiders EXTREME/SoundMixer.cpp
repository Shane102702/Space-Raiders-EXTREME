#include "SoundMixer.h"

SoundMixer::SoundMixer(SDL_Renderer* r) {
	// Default initialization.
	mixer = NULL;
	track = NULL;
	track2 = NULL;
	track3 = NULL;
	music = NULL;
	laserSound = NULL;
	enemyShotSound = NULL;
	healthPointGained = NULL;
	criticalHealth = NULL;

	this->r = r;
	if (r == nullptr) {
		SDL_Log("Renderer in class SoundMixer failed\n");
	}

	if (!MIX_Init()) {
		SDL_Log("Mixer failed.\n");
		return;
	}
	mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
	if (!mixer) {
		SDL_Log("Couldn't create mixer: %s\n", SDL_GetError());
		return;
	}

	setupSceneData();
}

SoundMixer::SoundMixer() {
	// Default initialization.
	mixer = NULL;
	track = NULL;
	track2 = NULL;
	track3 = NULL;
	music = NULL;
	laserSound = NULL;
	enemyShotSound = NULL;
	healthPointGained = NULL;
	criticalHealth = NULL;
}
SoundMixer::~SoundMixer() {

}

void SoundMixer::destroySoundMixer() {
	MIX_DestroyTrack(track);
	MIX_DestroyTrack(track2);
	MIX_DestroyTrack(track3);

	MIX_DestroyAudio(music);
	MIX_DestroyAudio(laserSound);
	MIX_DestroyAudio(enemyShotSound);
	MIX_DestroyAudio(healthPointGained);
	MIX_DestroyAudio(criticalHealth);

	MIX_Quit();
}

void SoundMixer::setClassParameters(SDL_Renderer* r) {
	this->r = r;
	if (r == nullptr) {
		SDL_Log("Renderer in class SoundMixer failed\n");
	}

	if (!MIX_Init()) {
		SDL_Log("Mixer failed.\n");
		return;
	}
	mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
	if (!mixer) {
		SDL_Log("Couldn't create mixer: %s\n", SDL_GetError());
		return;
	}

	setupSceneData();
}

void SoundMixer::setupSceneData() {
	loadSoundEffect(laserSound, "laser.wav");
	loadSoundEffect(enemyShotSound, "enemy_shot_down.wav");
	loadSoundEffect(healthPointGained, "health_point_gained.wav");
	loadSoundEffect(criticalHealth, "critical_health.wav");
	loadSoundEffect(pauseSound, "pause_sound.wav");
	loadSoundEffect(optionSelectionSound, "option_selection.wav");
	loadSoundEffect(menuMusic, "menu_theme.wav");
	loadSoundEffect(invincibilityPowerUpMusic, "im_invincible.wav");

	track = MIX_CreateTrack(mixer);
	if (!track) {
		SDL_Log("Couldn't create track: %s\n", SDL_GetError());
		return;
	}

	track2 = MIX_CreateTrack(mixer);
	if (!track2) {
		SDL_Log("Couldn't create track2\n");
		return;
	}

	track3 = MIX_CreateTrack(mixer);
	if (!track3) {
		SDL_Log("Couldn't create track2\n");
		return;
	}

	musicTrack = MIX_CreateTrack(mixer);
	if (!musicTrack) {
		SDL_Log("Couldn't create track2\n");
		return;
	}
}

void SoundMixer::playLazerSound() {
	MIX_SetTrackAudio(track2, laserSound);
	MIX_PlayTrack(track2, 0);
}

void SoundMixer::playExplosionSound() {
	MIX_SetTrackAudio(track, enemyShotSound);
	MIX_PlayTrack(track, 0);
}

void SoundMixer::playHealthPointSound() {
	MIX_SetTrackAudio(track, healthPointGained);
	MIX_PlayTrack(track, 0);
}

void SoundMixer::playMenuMusic() {
	MIX_SetTrackAudio(musicTrack, menuMusic);
	MIX_PlayTrack(musicTrack, 0);
}

/*
Loads the sound effects into the game so they can be played.
*/
void SoundMixer::loadSoundEffect(MIX_Audio*& audio, std::string filename) {
	std::string fileLocation = "Sounds\\" + filename;
	if (mixer == nullptr)
		return;
	audio = MIX_LoadAudio(mixer, fileLocation.c_str(), true);
	if (!audio) {
		SDL_Log("Couldn't load audio from %s %s", fileLocation.c_str(), SDL_GetError());
		return;
	}
}

void SoundMixer::playCriticalHealthSound(bool isCritical) {
	SDL_PropertiesID props = SDL_CreateProperties();
	MIX_SetTrackAudio(track3, criticalHealth);
	SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);

	if (isCritical) {
		MIX_PlayTrack(track3, props);
		SDL_DestroyProperties(props);
	}
	else {
		MIX_StopTrack(track3, 0);
	}	
}

void SoundMixer::pauseSoundEffects() {
	MIX_PauseTrack(track3);	// Mutes critical health sound.
	MIX_PauseTrack(track2);
	//MIX_PauseTrack(track);
	MIX_PauseTrack(musicTrack);
}

void SoundMixer::playPauseSound() {
	MIX_SetTrackAudio(track, pauseSound);
	MIX_PlayTrack(track, 0);
}

void SoundMixer::unpauseSoundEffects() {
	MIX_ResumeTrack(track);
	MIX_ResumeTrack(track2);
	MIX_ResumeTrack(track3);
	MIX_ResumeTrack(musicTrack);
}

void SoundMixer::playOptionSelectionSound() {
	MIX_SetTrackAudio(track, optionSelectionSound);
	MIX_PlayTrack(track, 0);
}

void SoundMixer::stopMenuMusic() {
	MIX_StopTrack(musicTrack, 0);
}

void SoundMixer::playInvincibleMusic() {
	MIX_SetTrackAudio(musicTrack, invincibilityPowerUpMusic);
	MIX_PlayTrack(musicTrack, 0);
	invincibility = true;
}

bool SoundMixer::invincibilityMusicStatus() {
	if (MIX_TrackPlaying(musicTrack)) {
		invincibility = true;
	}
	else
		invincibility = false;
	return invincibility;
}