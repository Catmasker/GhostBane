#ifndef GHOSTBANE_RESOURCE_H
#define GHOSTBANE_RESOURCE_H
#include "raylib.h"
#include <cstring>
#include <cstdio>

//---------------------Font-----------------------------
//*中文字类<singleton>
//*负责加载汉字
class Chinese_Font
{
private:
    Chinese_Font(){};
    Chinese_Font& operator=(const Chinese_Font&) = delete;
    Chinese_Font(const Chinese_Font&) = delete;
    static Chinese_Font* Font_Singleton;

    Font font;
public:
    static Chinese_Font* getInstance();
    void Font_update();
    Font getFont() const {return font;}
};



//---------------------Sound Manager-----------------------------
//*音效类<singleton>
//*负责音效初始化和播放函数
class SoundManager
{
private:
    SoundManager();
    ~SoundManager();
    SoundManager& operator=(const SoundManager&) = delete;
    SoundManager(const SoundManager&) = delete;
    static SoundManager* SoundManager_Singleton;

    Sound soundWeaponHit;
    Sound soundBossDeath;
    Sound soundBubbleShot;
    Sound soundButtonClick;
    Sound soundGameLose;
    Sound soundGameSuccess;
    Sound soundExplosion;
    Sound soundBeAttacked;
    Sound soundSkill_1;
    Sound soundSkill_2;
    Sound soundSkill_3;
    Sound soundTeleport_Boss;

    bool soundsLoaded;

public:
    static SoundManager* getInstance();
    void Initialize();  // 初始化音频设备（在窗口创建后调用）
    void LoadSounds();
    void UnloadSounds();

    // 播放音效方法
    void PlayWeaponHit();
    void PlayBossDeath();
    void PlayBubbleShot();
    void PlayButtonClick();
    void PlayGameLose();
    void PlayGameSuccess();
    void PlayExplosion();
    void PlayBeAttacked();
    void PlaySkill_1();
    void PlaySkill_2();
    void PlaySkill_3();
    void PlayTeleport();

    bool AreSoundsLoaded() const { return soundsLoaded; }
};

#endif //GHOSTBANE_RESOURCE_H