#pragma once
#include "raylib.h"
#include "raylib-cpp.hpp"
#include "time.hpp"
#include "entity.hpp"
#include "tools.hpp"
#include "animationHandler.hpp"
#include "doom.hpp"
#include "ini.h"
#include <unordered_map>

enum visible {
    OFF,
    ON
};

struct menu {
    enum selected {
        PLAY,
        SETTING,
        EXIT,
        UNKOWN,
        INVIS // used when you want to make the menu invisible (only going to be used with the settings menu)
    };

    struct settings {
        enum settingSelect {
            RESOLUTION,
            AUDIO,
            DIFF,
            FULL,
            HIGH,
            EXITSETTINGS,
            NONE
        };

        enum diff {
            EASY,
            NORMAL,
            HARD
        };

        enum full {
            FULL_OFF,
            FULL_ON
        };

        enum high {
            HIGH_OFF,
            HIGH_ON

        };

        enum audio {
            AUD0,
            AUD1,
            AUD2,
            AUD3,
            AUD4,
            AUD5,
            AUD6,
            AUD7,
            AUD8
        };

        enum res {
            RES0,
            RES1,
            RES2,
            RES3,
            RES4,
            RES5,
        };
    };
};

menu::selected selectedButton = menu::selected::UNKOWN;
menu::settings::settingSelect settingButton = menu::settings::settingSelect::NONE;

menu::settings::diff difficulty = menu::settings::diff::EASY; // gg fricking easy
menu::settings::full fullscreen = menu::settings::full::FULL_OFF;
menu::settings::high highlights = menu::settings::high::HIGH_ON;
menu::settings::audio audio = menu::settings::audio::AUD0;
menu::settings::res resolution = menu::settings::res::RES1;

visible menuVisible = ON;
visible hideTitle = OFF;

float alphaFade = 1.0f;
const float alphaSpeed = 0.005f; // how much per second will the alpha be reduced

float opacity = 0.0f;

// With all blocking the opacity variable (Need to create an opacity variable for EACH element)

static float settingOpacity = 0.0f;
static float audOpacity = 0.0f;
static float resOpacity = 0.0f;
static float diffOpacity = 0.0f;
static float fullOpacity = 0.0f;
static float highOpacity = 0.0f;
static float playOpacity = 0.0f;
static float exitsetOpacity = 0.0f;
static float exitOpacity = 0.0f;

static float settingGOpacity = 0.0f;
static float audGOpacity = 0.0f;
static float resGOpacity = 0.0f;
static float diffGOpacity = 0.0f;
static float fullGOpacity = 0.0f;
static float highGOpacity = 0.0f;
static float playGOpacity = 0.0f;
static float exitsetGOpacity = 0.0f;
static float exitGOpacity = 0.0f;

static float onOpacity = 0.0f;
static float onGOpacity = 0.0f;
static float offOpacity = 0.0f;
static float offGOpacity = 0.0f;

static float onHOpacity = 0.0f;
static float onHGOpacity = 0.0f;
static float offHOpacity = 0.0f;
static float offHGOpacity = 0.0f;

static float easyOpacity = 0.0f;
static float easyGOpacity = 0.0f;
static float normalOpacity = 0.0f;
static float normalGOpacity = 0.0f;
static float hardOpacity = 0.0f;
static float hardGOpacity = 0.0f;

static float aud0Opacity = 0.0f;
static float aud0GOpacity = 0.0f;
static float aud1Opacity = 0.0f;
static float aud1GOpacity = 0.0f;
static float aud2Opacity = 0.0f;
static float aud2GOpacity = 0.0f;
static float aud3Opacity = 0.0f;
static float aud3GOpacity = 0.0f;
static float aud4Opacity = 0.0f;
static float aud4GOpacity = 0.0f;
static float aud5Opacity = 0.0f;
static float aud5GOpacity = 0.0f;
static float aud6Opacity = 0.0f;
static float aud6GOpacity = 0.0f;
static float aud7Opacity = 0.0f;
static float aud7GOpacity = 0.0f;
static float aud8Opacity = 0.0f;
static float aud8GOpacity = 0.0f;

static float res0Opacity = 0.0f;
static float res0GOpacity = 0.0f;
static float res1Opacity = 0.0f;
static float res1GOpacity = 0.0f;
static float res2Opacity = 0.0f;
static float res2GOpacity = 0.0f;
static float res3Opacity = 0.0f;
static float res3GOpacity = 0.0f;
static float res4Opacity = 0.0f;
static float res4GOpacity = 0.0f;
static float res5Opacity = 0.0f;
static float res5GOpacity = 0.0f;

float fadeSpeed = 0.125f;

static int selectedMenu = menu::selected::PLAY;

// all this going to be used for the config.ini file
static int W;
static int H;
static int iniAUD;
static int iniDIFF;
static int iniFULL;
static int iniHIGH;
//---------------------------------------------------


bool hasEnded = false;
bool exitGame = false;

const float btnFadeInSpeed = 15.0f;
const float glowSpeed = 0.2f;

spriteHandler tex;
timer timedt;
audioHandler audHandler;

void loadSetting() {
    config conf;
    loadConfig("./config.ini", &conf);

    switch (conf.DIFFICULTY)
    {
    case 0:
        difficulty = menu::settings::diff::EASY;
        break;

    case 1:
        difficulty = menu::settings::diff::NORMAL;
        break;

    case 2:
        difficulty = menu::settings::diff::HARD;
        break;

    default:
        difficulty = menu::settings::diff::EASY;
        break;
    }

    switch (conf.WIDTH)
    {
    case 256:
        resolution = menu::settings::res::RES0;
        break;

    case 960:
        resolution = menu::settings::res::RES1;
        break;

    case 1280:
        resolution = menu::settings::res::RES2;
        break;

    case 1366:
        resolution = menu::settings::res::RES3;
        break;

    case 1600:
        resolution = menu::settings::res::RES4;
        break;

    case 1920:
        resolution = menu::settings::res::RES5;
        break;

    default:
        resolution = menu::settings::res::RES1;
        break;
    }

    switch (conf.AUDIO)
    {
    case 0:
        audio = menu::settings::audio::AUD0;
    break;

    case 1:
        audio = menu::settings::audio::AUD1;
        break;

    case 2:
        audio = menu::settings::audio::AUD2;
        break;

    case 3:
        audio = menu::settings::audio::AUD3;
        break;

    case 4:
        audio = menu::settings::audio::AUD4;
        break;

    case 5:
        audio = menu::settings::audio::AUD5;
        break;

    case 6:
        audio = menu::settings::audio::AUD6;
        break;

    case 7:
        audio = menu::settings::audio::AUD7;
        break;

    case 8:
        audio = menu::settings::audio::AUD8;
        break;

    default:
        audio = menu::settings::audio::AUD0;
        break;
    }

    switch (conf.FULLSCREEN)
    {
    case 0:
        fullscreen = menu::settings::full::FULL_OFF;
        break;

    case 1:
        fullscreen = menu::settings::full::FULL_ON;
        break;

    default:
        fullscreen = menu::settings::full::FULL_OFF;
        break;
    }

    switch (conf.HIGHLIGHT)
    {
    case 0:
        highlights = menu::settings::high::HIGH_OFF;
        break;

    case 1:
        highlights = menu::settings::high::HIGH_ON;
        break;

    default:
        highlights = menu::settings::high::HIGH_ON;
        break;
    }
}

void toggleFullSceenWindow(int windowW, int windowH) {
    if (!IsWindowFullscreen() && fullscreen == menu::settings::full::FULL_ON) {

        ToggleFullscreen();
        SetWindowSize(windowW, windowH);
    }
    else if (IsWindowFullscreen() && fullscreen == menu::settings::full::FULL_OFF) {
        ToggleFullscreen();
        SetWindowSize(windowW, windowH);
    }
}

// Check out this wall of pain and if statements //
void checkOpacity() {

    if (alphaFade < 0.0f) {
        alphaFade = 0.0f;
    }

    if (opacity > 1.0f) {
        opacity = 1.0f;
    }
    if (settingOpacity > 1.0f) {
        settingOpacity = 1.0f;
    }

    if (settingGOpacity > 0.05f) {
        settingGOpacity = 0.05f;
    }

    if (exitOpacity > 1.0f) {
        exitOpacity = 1.0f;
    }

    if (exitGOpacity > 0.05f) {
        exitGOpacity = 0.05f;
    }

    if (playOpacity > 1.0f) {
        playOpacity = 1.0f;
    }

    if (resOpacity > 1.0f) {
        resOpacity = 1.0f;
    }

    if (resGOpacity > 0.05f) {
        resGOpacity = 0.05f;
    }

    if (audOpacity > 1.0f) {
        audOpacity = 1.0f;
    }

    if (audGOpacity > 0.05f) {
        audGOpacity = 0.05f;
    }

    if (diffOpacity > 1.0f) {
        diffOpacity = 1.0f;
    }

    if (diffGOpacity > 0.05f) {
        diffGOpacity = 0.05f;
    }

    if (fullOpacity > 1.0f) {
        fullOpacity = 1.0f;
    }

    if (fullGOpacity > 0.05f) {
        fullGOpacity = 0.05f;
    }

    if (highOpacity > 1.0f) {
        highOpacity = 1.0f;
    }

    if (highGOpacity > 0.05f) {
        highGOpacity = 0.05f;
    }

    if (exitsetOpacity > 1.0f) {
        exitsetOpacity = 1.0f;
    }

    if (exitsetGOpacity > 0.05f) {
        exitsetGOpacity = 0.05f;
    }

    if (aud0Opacity > 1.0f) {
        aud0Opacity = 1.0f;
    }

    if (aud0GOpacity > 0.05f) {
        aud0GOpacity = 0.05f;
    }

    if (aud1Opacity > 1.0f) {
        aud1Opacity = 1.0f;
    }

    if (aud1GOpacity > 0.05f) {
        aud1GOpacity = 0.05f;
    }

    if (aud2Opacity > 1.0f) {
        aud2Opacity = 1.0f;
    }

    if (aud2GOpacity > 0.05f) {
        aud2GOpacity = 0.05f;
    }

    if (aud3Opacity > 1.0f) {
        aud3Opacity = 1.0f;
    }

    if (aud3GOpacity > 0.05f) {
        aud3GOpacity = 0.05f;
    }

    if (aud4Opacity > 1.0f) {
        aud4Opacity = 1.0f;
    }

    if (aud4GOpacity > 0.05f) {
        aud4GOpacity = 0.05f;
    }

    if (aud5Opacity > 1.0f) {
        aud5Opacity = 1.0f;
    }

    if (aud5GOpacity > 0.05f) {
        aud5GOpacity = 0.05f;
    }

    if (aud6Opacity > 1.0f) {
        aud6Opacity = 1.0f;
    }

    if (aud6GOpacity > 0.05f) {
        aud6GOpacity = 0.05f;
    }

    if (aud7Opacity > 1.0f) {
        aud7Opacity = 1.0f;
    }

    if (aud7GOpacity > 0.05f) {
        aud7GOpacity = 0.05f;
    }

    if (aud8Opacity > 1.0f) {
        aud8Opacity = 1.0f;
    }

    if (aud8GOpacity > 0.05f) {
        aud8GOpacity = 0.05f;
    }

    if (onOpacity > 1.0f) {
        onOpacity = 1.0f;
    }

    if (onGOpacity > 0.05f) {
        onGOpacity = 0.05f;
    }

    if (offOpacity > 1.0f) {
        offOpacity = 1.0f;
    }

    if (offGOpacity > 0.05f) {
        offGOpacity = 0.05f;
    }

    if (onHOpacity > 1.0f) {
        onHOpacity = 1.0f;
    }

    if (onHGOpacity > 0.05f) {
        onHGOpacity = 0.05f;
    }

    if (offHOpacity > 1.0f) {
        offHOpacity = 1.0f;
    }

    if (offHGOpacity > 0.05f) {
        offHGOpacity = 0.05f;
    }

    if (easyOpacity > 1.0f) {
        easyOpacity = 1.0f;
    }

    if (easyGOpacity > 0.05f) {
        easyGOpacity = 0.05f;
    }

    if (normalOpacity > 1.0f) {
        normalOpacity = 1.0f;
    }

    if (normalGOpacity > 0.05f) {
        normalGOpacity = 0.05f;
    }

    if (hardOpacity > 1.0f) {
        hardOpacity = 1.0f;
    }

    if (hardGOpacity > 0.05f) {
        hardGOpacity = 0.05f;
    }

    if (res0Opacity > 1.0f) {
        res0Opacity = 1.0f;
    }

    if (res0GOpacity > 0.05f) {
        res0GOpacity = 0.05f;
    }

    if (res1Opacity > 1.0f) {
        res1Opacity = 1.0f;
    }

    if (res1GOpacity > 0.05f) {
        res1GOpacity = 0.05f;
    }

    if (res2Opacity > 1.0f) {
        res2Opacity = 1.0f;
    }

    if (res2GOpacity > 0.05f) {
        res2GOpacity = 0.05f;
    }

    if (res3Opacity > 1.0f) {
        res3Opacity = 1.0f;
    }

    if (res3GOpacity > 0.05f) {
        res3GOpacity = 0.05f;
    }

    if (res4Opacity > 1.0f) {
        res4Opacity = 1.0f;
    }

    if (res4GOpacity > 0.05f) {
        res4GOpacity = 0.05f;
    }

    if (res5Opacity > 1.0f) {
        res5Opacity = 1.0f;
    }

    if (res5GOpacity > 0.05f) {
        res5GOpacity = 0.05f;
    }

    if (playGOpacity > 0.05f) {
        playGOpacity = 0.05f;
    }
}


// Updates all settings //
void update() {
    switch (audio)
    {
    case menu::settings::audio::AUD0:

        aud1GOpacity = 0.0f;
        aud1Opacity = 0.0f;

        aud0Opacity += GetFrameTime() * btnFadeInSpeed;
        aud0GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud0GOpacity));
        DrawTextureEx(tex.loadSprite("aud0.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud0Opacity));
        SetMusicVolume(currM.CURRENT, 0.0f);
        SetSoundVolume(currS.CURRENT, 0.0f);
        iniAUD = 0;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::audio::AUD1:

        aud0GOpacity = 0.0f;
        aud0Opacity = 0.0f;

        aud2GOpacity = 0.0f;
        aud2Opacity = 0.0f;

        aud1Opacity += GetFrameTime() * btnFadeInSpeed;
        aud1GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud1GOpacity));
        DrawTextureEx(tex.loadSprite("aud1.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud1Opacity));
       SetMusicVolume(currM.CURRENT, 0.125f);
       SetSoundVolume(currS.CURRENT, 0.125f);
        iniAUD = 1;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::audio::AUD2:

        aud1GOpacity = 0.0f;
        aud1Opacity = 0.0f;

        aud3GOpacity = 0.0f;
        aud3Opacity = 0.0f;

        aud2Opacity += GetFrameTime() * btnFadeInSpeed;
        aud2GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud2GOpacity));
        DrawTextureEx(tex.loadSprite("aud2.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud2Opacity));
        SetMusicVolume(currM.CURRENT, 0.250f);
        SetSoundVolume(currS.CURRENT, 0.250f);
        iniAUD = 2;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::audio::AUD3:

        aud2GOpacity = 0.0f;
        aud2Opacity = 0.0f;

        aud4GOpacity = 0.0f;
        aud4Opacity = 0.0f;

        aud3Opacity += GetFrameTime() * btnFadeInSpeed;
        aud3GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud3GOpacity));
        DrawTextureEx(tex.loadSprite("aud3.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud3Opacity));
        SetMusicVolume(currM.CURRENT, 0.375f);
        SetSoundVolume(currS.CURRENT, 0.375f);
        iniAUD = 3;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::audio::AUD4:

        aud3GOpacity = 0.0f;
        aud3Opacity = 0.0f;

        aud5GOpacity = 0.0f;
        aud5Opacity = 0.0f;

        aud4Opacity += GetFrameTime() * btnFadeInSpeed;
        aud4GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud4GOpacity));
        DrawTextureEx(tex.loadSprite("aud4.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud4Opacity));
       SetMusicVolume(currM.CURRENT, 0.5f);
       SetSoundVolume(currS.CURRENT, 0.5f);
        iniAUD = 4;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::audio::AUD5:

        aud4GOpacity = 0.0f;
        aud4Opacity = 0.0f;

        aud6GOpacity = 0.0f;
        aud6Opacity = 0.0f;

        aud5Opacity += GetFrameTime() * btnFadeInSpeed;
        aud5GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud5GOpacity));
        DrawTextureEx(tex.loadSprite("aud5.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud5Opacity));
       SetMusicVolume(currM.CURRENT, 0.625f);
       SetSoundVolume(currS.CURRENT, 0.625f);
        iniAUD = 5;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::audio::AUD6:

        aud5GOpacity = 0.0f;
        aud5Opacity = 0.0f;

        aud7GOpacity = 0.0f;
        aud7Opacity = 0.0f;

        aud6Opacity += GetFrameTime() * btnFadeInSpeed;
        aud6GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud6GOpacity));
        DrawTextureEx(tex.loadSprite("aud6.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud6Opacity));
       SetMusicVolume(currM.CURRENT, 0.75f);
       SetSoundVolume(currS.CURRENT, 0.75f);
        iniAUD = 6;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::audio::AUD7:

        aud6GOpacity = 0.0f;
        aud6Opacity = 0.0f;

        aud8GOpacity = 0.0f;
        aud8Opacity = 0.0f;

        aud7Opacity += GetFrameTime() * btnFadeInSpeed;
        aud7GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud7GOpacity));
        DrawTextureEx(tex.loadSprite("aud7.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud7Opacity));
       SetMusicVolume(currM.CURRENT, 0.875f);
       SetSoundVolume(currS.CURRENT, 0.875f);
        iniAUD = 7;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::audio::AUD8:

        aud7GOpacity = 0.0f;
        aud7Opacity = 0.0f;

        aud8Opacity += GetFrameTime() * btnFadeInSpeed;
        aud8GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud8GOpacity));
        DrawTextureEx(tex.loadSprite("aud8.png", AUD), { 450, 125 }, 0.0f, 1.0f, Fade(WHITE, aud8Opacity));
       SetMusicVolume(currM.CURRENT, 1.0f);
       SetSoundVolume(currS.CURRENT, 1.0f);
        iniAUD = 8;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    default:
        DrawTextureEx(tex.loadSprite("aud0.png", AUD), { 450, 125 }, 0.0f, 1.0f, WHITE);
       SetMusicVolume(currM.CURRENT, 0.0f);
       SetSoundVolume(currS.CURRENT, 0.0f);
        iniAUD = 0;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    }

    switch (difficulty)
    {
    case menu::settings::diff::EASY:

        normalGOpacity = 0.0f;
        normalOpacity = 0.0f;

        easyOpacity += GetFrameTime() * btnFadeInSpeed;
        easyGOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 400, 255 }, 0.0f, 1.5f, Fade(WHITE, easyGOpacity));
        DrawTextureEx(tex.loadSprite("easy.png", MENU), { 400, 255 }, 0.0f, 1.5f, Fade(WHITE, easyOpacity));
        iniDIFF = 0;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;

    case menu::settings::diff::NORMAL:

        easyGOpacity = 0.0f;
        easyOpacity = 0.0f;

        hardGOpacity = 0.0f;
        hardOpacity = 0.0f;

        normalOpacity += GetFrameTime() * btnFadeInSpeed;
        normalGOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 440, 240 }, 0.0f, 1.5f, Fade(WHITE, normalGOpacity));
        DrawTextureEx(tex.loadSprite("normal.png", MENU), { 440, 240 }, 0.0f, 1.5f, Fade(WHITE, normalOpacity));
        iniDIFF = 1;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;

    case menu::settings::diff::HARD:

        normalGOpacity = 0.0f;
        normalOpacity = 0.0f;

        hardOpacity += GetFrameTime() * btnFadeInSpeed;
        hardGOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 400, 250 }, 0.0f, 1.5f, Fade(WHITE, hardGOpacity));
        DrawTextureEx(tex.loadSprite("hard.png", MENU), { 400, 250 }, 0.0f, 1.5f, Fade(WHITE, hardOpacity));
        iniDIFF = 2;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;

    default:
        DrawTextureEx(tex.loadSprite("easy.png", MENU), { 400, 255 }, 0.0f, 1.5f, WHITE);
        iniDIFF = 0;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        break;
    }

    config full;
    loadConfig("./config.ini", &full);

    switch (fullscreen)
    {
    case menu::settings::full::FULL_OFF:

        onGOpacity = 0.0f;
        onOpacity = 0.0f;

        offOpacity += GetFrameTime() * btnFadeInSpeed;
        offGOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 400, 375 }, 0.0f, 1.5f, Fade(WHITE, offGOpacity));
        DrawTextureEx(tex.loadSprite("off.png", MENU), { 400, 375 }, 0.0f, 1.5f, Fade(WHITE, offOpacity));

        if (full.FULLSCREEN == 1) {
            toggleFullSceenWindow(W, H);
        }

        iniFULL = 0;

        checkOpacity();

        break;
    case menu::settings::full::FULL_ON:

        offGOpacity = 0.0f;
        offOpacity = 0.0f;

        onOpacity += GetFrameTime() * btnFadeInSpeed;
        onGOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 400, 375 }, 0.0f, 1.5f, Fade(WHITE, onGOpacity));
        DrawTextureEx(tex.loadSprite("on.png", MENU), { 400, 375 }, 0.0f, 1.5f, Fade(WHITE, onOpacity));
        if (full.FULLSCREEN == 0) {
            toggleFullSceenWindow(W, H);
        }
        iniFULL = 1;

        checkOpacity();

        break;
    }

    switch (highlights)
    {
    case menu::settings::high::HIGH_ON:

        offHGOpacity = 0.0f;
        offHOpacity = 0.0f;

        onHOpacity += GetFrameTime() * btnFadeInSpeed;
        onHGOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 400, 500 }, 0.0f, 1.5f, Fade(WHITE, onHGOpacity));
        DrawTextureEx(tex.loadSprite("on.png", MENU), { 400, 500 }, 0.0f, 1.5f, Fade(WHITE, onHOpacity));
        iniHIGH = 1;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;

    case menu::settings::high::HIGH_OFF:

        onHGOpacity = 0.0f;
        onHOpacity = 0.0f;

        offHOpacity += GetFrameTime() * btnFadeInSpeed;
        offHGOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 400, 500 }, 0.0f, 1.5f, Fade(WHITE, offHGOpacity));
        DrawTextureEx(tex.loadSprite("off.png", MENU), { 400, 500 }, 0.0f, 1.5f, Fade(WHITE, offHOpacity));
        iniHIGH = 0;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;

    default:
        DrawTextureEx(tex.loadSprite("on.png", MENU), { 400, 500 }, 0.0f, 1.5f, WHITE);
        iniHIGH = 1;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();
        break;
    }

    switch (resolution)
    {
    case menu::settings::res::RES0:

        res1GOpacity = 0.0f;
        res1Opacity = 0.0f;

        res0Opacity += GetFrameTime() * btnFadeInSpeed;
        res0GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res0GOpacity));
        DrawTextureEx(tex.loadSprite("256.png", RES), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res0Opacity));
        SetWindowSize(256,144);

        W = 256;
        H = 144;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::res::RES1:

        res0GOpacity = 0.0f;
        res0Opacity = 0.0f;

        res2GOpacity = 0.0f;
        res2Opacity = 0.0f;

        res1Opacity += GetFrameTime() * btnFadeInSpeed;
        res1GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res1GOpacity));
        DrawTextureEx(tex.loadSprite("960.png", RES), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res1Opacity));
        SetWindowSize(960, 540);

        W = 960;
        H = 540;
               
        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::res::RES2:

        res1GOpacity = 0.0f;
        res1Opacity = 0.0f;

        res3GOpacity = 0.0f;
        res3Opacity = 0.0f;

        res2Opacity += GetFrameTime() * btnFadeInSpeed;
        res2GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("1280.png", UI), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res2GOpacity));
        DrawTextureEx(tex.loadSprite("1280.png", RES), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res2Opacity));
        SetWindowSize(1280, 720);

        W = 1280;
        H = 720;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::res::RES3:

        res2GOpacity = 0.0f;
        res2Opacity = 0.0f;

        res4GOpacity = 0.0f;
        res4Opacity = 0.0f;

        res3Opacity += GetFrameTime() * btnFadeInSpeed;
        res3GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res3GOpacity));
        DrawTextureEx(tex.loadSprite("1366.png", RES), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res3Opacity));
        SetWindowSize(1366, 768);

        W = 1366;
        H = 768;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::res::RES4:

        res3GOpacity = 0.0f;
        res3Opacity = 0.0f;

        res5GOpacity = 0.0f;
        res5Opacity = 0.0f;

        res4Opacity += GetFrameTime() * btnFadeInSpeed;
        res4GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res4GOpacity));
        DrawTextureEx(tex.loadSprite("1600.png", RES), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res4Opacity));
        SetWindowSize(1600, 900);

        W = 1600;
        H = 900;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    case menu::settings::res::RES5:

        res4GOpacity = 0.0f;
        res4Opacity = 0.0f;

        res5Opacity += GetFrameTime() * btnFadeInSpeed;
        res5GOpacity += GetFrameTime() * glowSpeed;

        DrawTextureEx(tex.loadSprite("black.png", UI), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res5GOpacity));
        DrawTextureEx(tex.loadSprite("1920.png", RES), { 480, 10 }, 0.0f, 1.0f, Fade(WHITE, res5Opacity));
        SetWindowSize(1920, 1080);

        W = 1920;
        H = 1080;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    default:
        DrawTextureEx(tex.loadSprite("960.png", RES), { 480, 10 }, 0.0f, 1.0f, WHITE);
        SetWindowSize(960, 540);

        W = 960;
        H = 540;

        isSoundUnlocked = unlock::UNLOCKED;
        PlaySound(audHandler.loadAudio("settingselect.mp3", SFX_UI));
        soundConfigLoad();

        checkOpacity();

        break;
    }

    iniSave(W, H, iniAUD, iniDIFF, iniFULL, iniHIGH);
}

void menuInit() {

    checkOpacity();

    if (!hasEnded) {
        loadSetting();

        if (timedt.getDelta() >= 2.0f && timedt.getDelta() <= 3.5f) {
            DrawTextureEx(tex.loadSprite("warbladeWHITE.png", UI), { 750 , 180 }, 0.0f, 2.0f, Fade(WHITE, (timedt.getDelta() - (2.0f)) / 0.8f));
        }
        else if (timedt.getDelta() >= 3.5f && timedt.getDelta() <= 8.0f) {
            DrawTextureEx(tex.loadSprite("recreationWHITE.png", UI), { 580, 200 }, 0.0f, 2.0f, Fade(WHITE, (timedt.getDelta() - (3.5f)) / 1.2f));
            DrawTextureEx(tex.loadSprite("warbladeWHITE.png", UI), { 750, 180 }, 0.0f, 2.0f, WHITE);
        }
        else if (timedt.getDelta() >= 8.0f && timedt.getDelta() <= 18.0f) {
            DrawTextureEx(tex.loadSprite("title.png", UI), { 580, 200 }, 0.0f, 2.0f, Fade(WHITE, opacity += fadeSpeed));
            DrawTextureEx(tex.loadSprite("play.png", MENU), { 400, 500 }, 0.0f, 2.0f, Fade(WHITE, opacity += fadeSpeed));
            DrawTextureEx(tex.loadSprite("setting.png", MENU), { 1100, 500 }, 0.0f, 2.0f, Fade(WHITE, opacity += fadeSpeed));
            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 710, 700 }, 0.0f, 2.0f, Fade(WHITE, opacity += fadeSpeed));
            DrawRectangle(0, 0, virtualResolutions::VIRTUAL_WIDTH, virtualResolutions::VIRTUAL_HEIGHT, Fade(WHITE, alphaFade -= alphaSpeed * (timedt.getDelta() - (8.0f))));

        }
        else if (timedt.getDelta() >= 18.0f) {
            DrawTextureEx(tex.loadSprite("title.png", UI), { 580, 200 }, 0.0f, 2.0f, WHITE);
                DrawTextureEx(tex.loadSprite("playH.png", MENU), { 400, 500 }, 0.0f, 2.0f, WHITE);
                DrawTextureEx(tex.loadSprite("setting.png", MENU), { 1100, 500 }, 0.0f, 2.0f, WHITE);
                DrawTextureEx(tex.loadSprite("exit.png", MENU), { 710, 700 }, 0.0f, 2.0f, WHITE);

            hasEnded = true;
        }
    }
    else {

        // Need to draw it twice to avoid flickering //
        if (hideTitle == OFF) {
            DrawTextureEx(tex.loadSprite("title.png", UI), { 580, 200 }, 0.0f, 2.0f, WHITE);
        }

        if (selectedButton == menu::selected::UNKOWN) {
            soundConfigLoad();

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            DrawTextureEx(tex.loadSprite("play.png", MENU), { 400, 500 }, 0.0f, 2.0f, WHITE);
            DrawTextureEx(tex.loadSprite("setting.png", MENU), { 1100, 500 }, 0.0f, 2.0f, WHITE);
            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 710, 700 }, 0.0f, 2.0f, WHITE);

            // To make sure the player is not stuck when the menu starts //
            selectedButton = menu::selected::PLAY;
        }


        if (selectedButton == menu::selected::SETTING) {
            soundConfigLoad();

            resOpacity = 0.0f;
            resGOpacity = 0.0f;

            playOpacity = 0.0f;
            exitOpacity = 0.0f;

            playGOpacity = 0.0f;
            exitGOpacity = 0.0f;

            settingOpacity += GetFrameTime() * btnFadeInSpeed;
            settingGOpacity += GetFrameTime() * glowSpeed;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            checkOpacity();

            DrawTextureEx(tex.loadSprite("play.png", MENU), { 400, 500 }, 0.0f, 2.0f, WHITE);

            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 710, 700 }, 0.0f, 2.0f, WHITE);

            DrawTextureEx(tex.loadSprite("black.png", UI), { 1100, 500 }, 0.0f, 2.0f, Fade(BLACK, settingGOpacity));
            DrawTextureEx(tex.loadSprite("settingH.png", MENU), { 1100, 500 }, 0.0f, 2.0f, Fade(WHITE, settingOpacity));
             
        }

        if (settingButton == menu::settings::settingSelect::RESOLUTION) {
            selectedButton = menu::selected::INVIS;
            hideTitle = ON;

            settingOpacity = 0.0f;
            settingGOpacity = 0.0f;

            audOpacity = 0.0f;
            audGOpacity = 0.0f;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));
            
            resOpacity += GetFrameTime() * btnFadeInSpeed;
            resGOpacity += GetFrameTime() * glowSpeed;

            DrawTextureEx(tex.loadSprite("black.png", UI), { 100, 0 }, 0.0f, 1.5f, Fade(BLACK, resGOpacity));
            DrawTextureEx(tex.loadSprite("res.png", MENU), { 100, 0 }, 0.0f, 1.5f, Fade(WHITE, resOpacity));

            DrawTextureEx(tex.loadSprite("audio.png", MENU), { 100, 125 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("diff.png", MENU), { 100, 250 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("full.png", MENU), { 100, 375 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("high.png", MENU), { 100, 500 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 100, 700 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("arrow.png", MENU), { 30, 55 }, 0.0f, 0.5f, WHITE);

            update();

        }

        if (settingButton == menu::settings::settingSelect::AUDIO) {

            resOpacity = 0.0f;
            resGOpacity = 0.0f;

            diffOpacity = 0.0f;
            diffGOpacity = 0.0f;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            audOpacity += GetFrameTime() * btnFadeInSpeed;
            audGOpacity += GetFrameTime() * glowSpeed;

            DrawTextureEx(tex.loadSprite("res.png", MENU), { 100, 0 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("black.png", UI), { 100, 125 }, 0.0f, 1.5f, Fade(BLACK, audGOpacity));
            DrawTextureEx(tex.loadSprite("audio.png", MENU), { 100, 125 }, 0.0f, 1.5f, Fade(WHITE, audOpacity));

            DrawTextureEx(tex.loadSprite("diff.png", MENU), { 100, 250 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("full.png", MENU), { 100, 375 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("high.png", MENU), { 100, 500 }, 0.0f, 1.5f, WHITE);   

            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 100, 700 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("arrow.png", MENU), { 100, 180 }, 0.0f, 0.5f, WHITE);

            update();
        }

        if (settingButton == menu::settings::settingSelect::DIFF) {

            audOpacity = 0.0f;
            audGOpacity = 0.0f;

            fullOpacity = 0.0f;
            fullGOpacity = 0.0f;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            diffOpacity += GetFrameTime() * btnFadeInSpeed;
            diffGOpacity += GetFrameTime() * glowSpeed;

            DrawTextureEx(tex.loadSprite("res.png", MENU), { 100, 0 }, 0.0f, 1.5f, WHITE);
            DrawTextureEx(tex.loadSprite("audio.png", MENU), { 100, 125 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("black.png", UI), { 100, 250 }, 0.0f, 1.5f, Fade(WHITE, diffGOpacity));
            DrawTextureEx(tex.loadSprite("diff.png", MENU), { 100, 250 }, 0.0f, 1.5f, Fade(WHITE, diffOpacity));

            DrawTextureEx(tex.loadSprite("full.png", MENU), { 100, 375 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("high.png", MENU), { 100, 500 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 100, 700 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("arrow.png", MENU), { 40, 305 }, 0.0f, 0.5f, WHITE);

            update();
        }

        if (settingButton == menu::settings::settingSelect::FULL) {

            diffOpacity = 0.0f;
            diffGOpacity = 0.0f;

            highOpacity = 0.0f;
            highGOpacity = 0.0f;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            fullOpacity += GetFrameTime() * btnFadeInSpeed;
            fullGOpacity += GetFrameTime() * glowSpeed;

            DrawTextureEx(tex.loadSprite("res.png", MENU), { 100, 0 }, 0.0f, 1.5f, WHITE);
            DrawTextureEx(tex.loadSprite("audio.png", MENU), { 100, 125 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("diff.png", MENU), { 100, 250 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("black.png", UI), { 100, 375 }, 0.0f, 1.5f, Fade(WHITE, fullGOpacity));
            DrawTextureEx(tex.loadSprite("full.png", MENU), { 100, 375 }, 0.0f, 1.5f, Fade(WHITE, fullOpacity));

            DrawTextureEx(tex.loadSprite("high.png", MENU), { 100, 500 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 100, 700 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("arrow.png", MENU), { 40, 430 }, 0.0f, 0.5f, WHITE);

            update();

        }

        if (settingButton == menu::settings::settingSelect::HIGH) {

            fullOpacity = 0.0f;
            fullGOpacity = 0.0f;

            exitOpacity = 0.0f;
            exitGOpacity = 0.0f;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            highOpacity += GetFrameTime() * btnFadeInSpeed;
            highGOpacity += GetFrameTime() * glowSpeed;

            DrawTextureEx(tex.loadSprite("res.png", MENU), { 100, 0 }, 0.0f, 1.5f, WHITE);
            DrawTextureEx(tex.loadSprite("audio.png", MENU), { 100, 125 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("diff.png", MENU), { 100, 250 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("full.png", MENU), { 100, 375 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("black.png", UI), { 100, 500 }, 0.0f, 1.5f, Fade(WHITE, highGOpacity));
            DrawTextureEx(tex.loadSprite("high.png", MENU), { 100, 500 }, 0.0f, 1.5f, Fade(WHITE, highOpacity));

            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 100, 700 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("arrow.png", MENU), { 40, 555 }, 0.0f, 0.5f, WHITE);

            update();
        }

        if (settingButton == menu::settings::settingSelect::EXITSETTINGS) {

            highOpacity = 0.0f;
            highGOpacity = 0.0f;

            exitOpacity += GetFrameTime() * btnFadeInSpeed;
            exitGOpacity += GetFrameTime() * glowSpeed;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            checkOpacity();

            DrawTextureEx(tex.loadSprite("res.png", MENU), { 100, 0 }, 0.0f, 1.5f, WHITE);
            DrawTextureEx(tex.loadSprite("audio.png", MENU), { 100, 125 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("diff.png", MENU), { 100, 250 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("full.png", MENU), { 100, 375 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("high.png", MENU), { 100, 500 }, 0.0f, 1.5f, WHITE);

            DrawTextureEx(tex.loadSprite("black.png", UI), { 100, 700 }, 0.0f, 1.5f, Fade(BLACK, exitGOpacity));
            DrawTextureEx(tex.loadSprite("exitH.png", MENU), { 100, 700 }, 0.0f, 1.5f, Fade(WHITE, exitOpacity));

            update();
        }

        if (selectedButton == menu::selected::PLAY) {

            soundConfigLoad();

            settingOpacity = 0.0f;
            exitOpacity = 0.0f;

            settingGOpacity = 0.0f;
            exitGOpacity = 0.0f;

            playOpacity += GetFrameTime() * btnFadeInSpeed;
            playGOpacity += GetFrameTime() * glowSpeed;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            checkOpacity();

            DrawTextureEx(tex.loadSprite("black.png", UI), { 400, 500 }, 0.0f, 2.0f, Fade(BLACK, playGOpacity));
            DrawTextureEx(tex.loadSprite("playH.png", MENU), { 400, 500 }, 0.0f, 2.0f, Fade(WHITE, playOpacity));

            DrawTextureEx(tex.loadSprite("setting.png", MENU), { 1100, 500 }, 0.0f, 2.0f, WHITE);

            DrawTextureEx(tex.loadSprite("exit.png", MENU), { 710, 700 }, 0.0f, 2.0f, WHITE);

            if (IsKeyPressed(KEY_ENTER)) {
                menuVisible = visible::OFF;
            }
        }

        if (selectedButton == menu::selected::EXIT) {
            soundConfigLoad();

            settingOpacity = 0.0f;
            playOpacity = 0.0f;

            settingGOpacity = 0.0f;
            playGOpacity = 0.0f;

            exitOpacity += GetFrameTime() * btnFadeInSpeed;
            exitGOpacity += GetFrameTime() * glowSpeed;

            isSoundUnlocked = unlock::UNLOCKED;
            PlaySound(audHandler.loadAudio("select.mp3", SFX_UI));

            checkOpacity();

            DrawTextureEx(tex.loadSprite("play.png", MENU), { 400, 500 }, 0.0f, 2.0f, WHITE);

            DrawTextureEx(tex.loadSprite("setting.png", MENU), { 1100, 500 }, 0.0f, 2.0f, WHITE);

            DrawTextureEx(tex.loadSprite("black.png", UI), { 710, 700 }, 0.0f, 2.0f, Fade(BLACK, exitGOpacity));
            DrawTextureEx(tex.loadSprite("exitH.png", MENU), { 710, 700 }, 0.0f, 2.0f, Fade(WHITE, exitOpacity));
        }

        /////////////////////////////////
        // MAIN CONTROLS FOR SELECTING //
        /////////////////////////////////

        if (IsKeyPressed(KEY_RIGHT) && (selectedButton == menu::selected::PLAY || selectedButton == menu::selected::EXIT)) {
            selectedButton = menu::selected::SETTING;
        }
        else if (IsKeyPressed(KEY_LEFT) && (selectedButton == menu::selected::SETTING || selectedButton == menu::selected::EXIT)) {
            selectedButton = menu::selected::PLAY;
        }
        else if (IsKeyPressed(KEY_UP) && selectedButton == menu::selected::EXIT) {
            selectedButton = menu::selected::PLAY;
        }
        else if (IsKeyPressed(KEY_DOWN) && (selectedButton == menu::selected::PLAY || selectedButton == menu::selected::SETTING)) {
            selectedButton = menu::selected::EXIT;
        }
        else if (IsKeyPressed(KEY_ENTER) && selectedButton == menu::selected::SETTING) {
            settingButton = menu::settings::settingSelect::RESOLUTION;
        }
        else if (IsKeyPressed(KEY_DOWN) && settingButton == menu::settings::settingSelect::RESOLUTION) {
            settingButton = menu::settings::settingSelect::AUDIO;
        }
        else if (IsKeyPressed(KEY_DOWN) && settingButton == menu::settings::settingSelect::AUDIO) {
            settingButton = menu::settings::settingSelect::DIFF;
        }
        else if (IsKeyPressed(KEY_DOWN) && settingButton == menu::settings::settingSelect::DIFF) {
            settingButton = menu::settings::settingSelect::FULL;
        }
        else if (IsKeyPressed(KEY_DOWN) && settingButton == menu::settings::settingSelect::FULL) {
            settingButton = menu::settings::settingSelect::HIGH;
        }
        else if (IsKeyPressed(KEY_DOWN) && settingButton == menu::settings::settingSelect::HIGH) {
            settingButton = menu::settings::settingSelect::EXITSETTINGS;
        }
        else if (IsKeyPressed(KEY_UP) && settingButton == menu::settings::settingSelect::EXITSETTINGS) {
            settingButton = menu::settings::settingSelect::HIGH;
        }
        else if (IsKeyPressed(KEY_UP) && settingButton == menu::settings::settingSelect::HIGH) {
            settingButton = menu::settings::settingSelect::FULL;
        }
        else if (IsKeyPressed(KEY_UP) && settingButton == menu::settings::settingSelect::FULL) {
            settingButton = menu::settings::settingSelect::DIFF;
        }
        else if (IsKeyPressed(KEY_UP) && settingButton == menu::settings::settingSelect::DIFF) {
            settingButton = menu::settings::settingSelect::AUDIO;
        }
        else if (IsKeyPressed(KEY_UP) && settingButton == menu::settings::settingSelect::AUDIO) {
            settingButton = menu::settings::settingSelect::RESOLUTION;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::DIFF && difficulty == menu::settings::diff::EASY) {
            difficulty = menu::settings::diff::NORMAL;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::DIFF && difficulty == menu::settings::diff::NORMAL) {
            difficulty = menu::settings::diff::HARD;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::DIFF && difficulty == menu::settings::diff::HARD) {
            difficulty = menu::settings::diff::NORMAL;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::DIFF && difficulty == menu::settings::diff::NORMAL) {
            difficulty = menu::settings::diff::EASY;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::FULL && fullscreen == menu::settings::full::FULL_OFF) {
            fullscreen = menu::settings::full::FULL_ON;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::FULL && fullscreen == menu::settings::full::FULL_OFF) {
            fullscreen = menu::settings::full::FULL_ON;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::FULL && fullscreen == menu::settings::full::FULL_ON) {
            fullscreen = menu::settings::full::FULL_OFF;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::FULL && fullscreen == menu::settings::full::FULL_ON) {
            fullscreen = menu::settings::full::FULL_OFF;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::HIGH && highlights == menu::settings::high::HIGH_ON) {
            highlights = menu::settings::high::HIGH_OFF;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::HIGH && highlights == menu::settings::high::HIGH_ON) {
            highlights = menu::settings::high::HIGH_OFF;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::HIGH && highlights == menu::settings::high::HIGH_OFF) {
            highlights = menu::settings::high::HIGH_ON;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::HIGH && highlights == menu::settings::high::HIGH_OFF) {
            highlights = menu::settings::high::HIGH_ON;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD0) {
            audio = menu::settings::audio::AUD1;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD1) {
            audio = menu::settings::audio::AUD2;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD2) {
            audio = menu::settings::audio::AUD3;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD3) {
            audio = menu::settings::audio::AUD4;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD4) {
            audio = menu::settings::audio::AUD5;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD5) {
            audio = menu::settings::audio::AUD6;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD6) {
            audio = menu::settings::audio::AUD7;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD7) {
            audio = menu::settings::audio::AUD8;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD1) {
            audio = menu::settings::audio::AUD0;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD2) {
            audio = menu::settings::audio::AUD1;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD3) {
            audio = menu::settings::audio::AUD2;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD4) {
            audio = menu::settings::audio::AUD3;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD5) {
            audio = menu::settings::audio::AUD4;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD6) {
            audio = menu::settings::audio::AUD5;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD7) {
            audio = menu::settings::audio::AUD6;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::AUDIO && audio == menu::settings::audio::AUD8) {
            audio = menu::settings::audio::AUD7;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES0) {
            resolution = menu::settings::res::RES1;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES1) {
            resolution = menu::settings::res::RES2;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES2) {
                resolution = menu::settings::res::RES3;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES3) {
            resolution = menu::settings::res::RES4;
        }
        else if (IsKeyPressed(KEY_RIGHT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES4) {
                resolution = menu::settings::res::RES5;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES1) {
            resolution = menu::settings::res::RES0;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES2) {
            resolution = menu::settings::res::RES1;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES3) {
                resolution = menu::settings::res::RES2;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES4) {
            resolution = menu::settings::res::RES3;
        }
        else if (IsKeyPressed(KEY_LEFT) && settingButton == menu::settings::settingSelect::RESOLUTION && resolution == menu::settings::res::RES5) {
                resolution = menu::settings::res::RES4;
        }
        else if (IsKeyPressed(KEY_ENTER) && settingButton == menu::settings::settingSelect::EXITSETTINGS) {
            selectedButton = menu::selected::UNKOWN;
            settingButton = menu::settings::settingSelect::NONE;

            hideTitle = OFF;
        }
        else if (IsKeyPressed(KEY_ENTER) && selectedButton == menu::selected::EXIT) {
            exitGame = true;
        }
    }
}

// little test for doom.hpp
void test() {
    DrawTextureEx(tex.loadSprite("supernova0.png", BACKGROUND), { 0, 0 }, 0.0f, 5.0f, WHITE);
}