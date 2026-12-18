#pragma once
#include "raylib-cpp.hpp"
#include "raylib.h"
#include "ini.h"
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>
#include <memory> // unique_ptr

struct Projectile;
struct Enemy;
struct Player;



// Use this to declare what "type" the sprite is //
enum spriteType {
	BACKGROUND,
	ENTITY,
	ANIMATION,
	UI,
	MENU,
	AUD,
	RES,
	PROJECTILE,
	ENEMY
};

// divinding this by 5 gives you a scaler for an image of size 320x320
enum spriteSize {
	R64x64 = 1,
	R128x128 = 2,
	R192x192 = 3,
	R256x256 = 4,
	R320x320 = 5,
	R512x512 = 8,
	R640x640 = 10
};

enum audioType {
	OST,
	SFX_ENTITY,
	SFX_UI
};

enum projectileType {
	BULLET,
	TWIN_BULLET,
	SHOTGUN,
	BARRIER, // Short range wave that damages and blocks  
	MISSLE,
};


// og game reference https://strategywiki.org/wiki/Warblade/Enemies
enum enemyType {
	BATTERFLY, // charges straight down
	MOTHWING, // Loads spawn at once using the organize_left and organize_right movement
	BIG_MOTHWING, // periodically shoots a bullet at the current player's location while going side to side
	UFO, // Big, constantly shoots tracking missles, lower hp to balance?
	TANKER, // Big bullet sponge with no way to damage player, drops loads of score on death, uses HOVER_RANDOM
};

// What enemies will be initialized with
enum movementType { 
	DOWN,
	DOWN_WAVE, // multiple enemies start on top of each other and slowly fan out
	SIN_WAVE,
	ORGANIZE_LEFT, // Enemies go down 3/4 of the screen until swooping inwards into a randomly assigned grid
	ORGANIZE_RIGHT, // same as above but from the right
	HOVER_TOP, // Goes left and right across the top of the screen
	HOVER_RANDOM // Goes from current point to random point on screen above the player in the play area constantly
};

// Used for temporarly locking sound effects so they don't repeat 100 times a ms.
enum unlock {
	UNLOCKED,
	LOCKED
};

inline int isSoundUnlocked = unlock::UNLOCKED;

struct currentMusic {
	Music CURRENT;
};

struct currentSound {
	Sound CURRENT;
};

inline currentMusic currM;
inline currentSound currS;
inline config audioConf;

// Virtual resolution for scaling //
struct virtualResolutions{
	static const int VIRTUAL_WIDTH = 1920;
	static const int VIRTUAL_HEIGHT = 1080;
};

struct spriteHandler {

	const char* prefix = "media/textures/";
	std::unordered_map<const char*, Texture2D> textures;

	// Load the texture and cahces it inside an unordered map for faster lookup
	// And to not cause memory leaks.

	 Texture2D& loadSprite(const char* name, int spriteType) {

		switch (spriteType) {
		case BACKGROUND:
			prefix = "media/textures/background/";
		break;

		case ENTITY:
			prefix = "media/textures/entity/";
		break;

		case ANIMATION:
			prefix = "media/textures/anim/";
		break;

		case UI:
			prefix = "media/textures/UI/menu/";
		break;

		case AUD:
			prefix = "media/textures/UI/menu/audio/";
		break;

		case RES:
			prefix = "media/textures/UI/menu/res/";
			break;
		case PROJECTILE:
			prefix = "media/textures/entity/projectile/";
			break;
		case ENEMY:
			prefix = "media/textures/entity/enemy/";
			break;
		default:
			prefix = "media/textures/";
		break;
		}

		std::string result(std::string(prefix) + name);

		if (!textures.contains(name)) {
			textures[name] = LoadTexture(result.c_str());
		}

		return textures.at(name);
	};
};


// Same thing as the sprite handler but it loads and caches audio //
struct audioHandler {

	const char* audPrefix = "media/audio/";
	std::unordered_map<const char*, Sound> audio;

	Sound& loadAudio(const char* name, int audioType) {
		if (isSoundUnlocked == unlock::UNLOCKED) {
			isSoundUnlocked = unlock::LOCKED;

			switch (audioType) {
			case OST:
				audPrefix = "media/audio/ost/";
				break;

			case SFX_ENTITY:
				audPrefix = "media/audio/sfx/entity/";
				break;

			case SFX_UI:
				audPrefix = "media/audio/sfx/UI/";
				break;

			default:
				audPrefix = "media/audio/";
				break;
			}

			std::string audResult(std::string(audPrefix) + name);

			if (!audio.contains(name)) {
				audio[name] = LoadSound(audResult.c_str());
			}

			currS.CURRENT = audio.at(name);
			return audio.at(name);
		}
		// TODO: if this is reached something bad might happen with no return statement
		//return ;
	}
};

// Only used for ingame music (not sound effects)
struct musicStream {
	const char* musicPrefix = "media/audio/ost/";
	std::unordered_map<const char*, Music> music;

	Music& loadMusic(const char* name) {

		std::string musicResult(std::string(musicPrefix) + name);

		if (!music.contains(name)) {
			music[name] = LoadMusicStream(musicResult.c_str());
		}

		currM.CURRENT = music.at(name);
		return music.at(name);
	}
};

// LOADS CONFIG TO UPDATE THE AUDIO LEVELS //

inline void audioConfigLoad() {

	loadConfig("./config.ini", &audioConf);

	switch (audioConf.AUDIO){
	case 0:
		SetMusicVolume(currM.CURRENT, 0.0f);
		break;

	case 1:
		SetMusicVolume(currM.CURRENT, 0.125f);
		break;

	case 2:
		SetMusicVolume(currM.CURRENT, 0.250f);
		break;

	case 3:
		SetMusicVolume(currM.CURRENT, 0.375f);
		break;

	case 4:
		SetMusicVolume(currM.CURRENT, 0.5f);
		break;

	case 5:
		SetMusicVolume(currM.CURRENT, 0.625f);
		break;

	case 6:
		SetMusicVolume(currM.CURRENT, 0.75f);
		break;

	case 7:
		SetMusicVolume(currM.CURRENT, 0.875f);
		break;

	case 8:
		SetMusicVolume(currM.CURRENT, 1.0f);
		break;

	default:
		SetMusicVolume(currM.CURRENT, 0.0f);
		break;
	}
}

inline void soundConfigLoad() {

	loadConfig("./config.ini", &audioConf);

	switch (audioConf.AUDIO) {
	case 0:
		SetSoundVolume(currS.CURRENT, 0.0f);
		break;

	case 1:
		SetSoundVolume(currS.CURRENT, 0.125f);
		break;

	case 2:
		SetSoundVolume(currS.CURRENT, 0.250f);
		break;

	case 3:
		SetSoundVolume(currS.CURRENT, 0.375f);
		break;

	case 4:
		SetSoundVolume(currS.CURRENT, 0.5f);
		break;

	case 5:
		SetSoundVolume(currS.CURRENT, 0.625f);
		break;

	case 6:
		SetSoundVolume(currS.CURRENT, 0.75f);
		break;

	case 7:
		SetSoundVolume(currS.CURRENT, 0.875f);
		break;

	case 8:
		SetSoundVolume(currS.CURRENT, 1.0f);
		break;

	default:
		SetSoundVolume(currS.CURRENT, 0.0f);
		break;
	}
}

struct projectileHandler{
private:
	const int maxSize = 1024;
	std::vector<std::unique_ptr<Projectile>> projectiles;
	friend struct entityHandler;

public:
	projectileHandler();
	~projectileHandler();
	

	void append(Texture2D const &tex, raylib::Vector2 const &pos, projectileType const &bulletType);
	void update();
	void Draw();
};
struct entityHandler {
private:
	const int maxSize = 1024;
	std::vector<std::unique_ptr<Enemy>> enemies;

public:
	int score = 0;
	entityHandler() = default;
	~entityHandler() = default;

	void append(Texture2D const& tex, raylib::Vector2 const& pos, float speed, int damage, int health, std::string const& moveType, int scoreVal = 100, spriteSize size = R128x128);
	void update();
	void Draw();
	void checkCollisions(projectileHandler& projectiles, Player& player);
};

struct Handlers
{
	musicStream &music;
	projectileHandler &projectiles;
	spriteHandler &sprites;
	entityHandler &entities;

};