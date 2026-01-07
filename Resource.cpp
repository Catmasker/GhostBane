#include "Resource.h"


//------------Font-------------------
Chinese_Font* Chinese_Font::Font_Singleton = nullptr;
Chinese_Font* Chinese_Font::getInstance()
{
    if (Font_Singleton == nullptr) {
        Font_Singleton = new Chinese_Font();
    }
    return Font_Singleton;
}

void Chinese_Font::Font_update()
{
    const char* fontPath = "C:/Windows/Fonts/simhei.ttf";
    int character_list[] = {
        // 数字 0-9
        0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039,

        // 大写英文字母 A-Z
        0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047, 0x0048, 0x0049, 0x004A,
        0x004B, 0x004C, 0x004D, 0x004E, 0x004F, 0x0050, 0x0051, 0x0052, 0x0053, 0x0054,
        0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x005A,

        // 小写英文字母 a-z
        0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068, 0x0069, 0x006A,
        0x006B, 0x006C, 0x006D, 0x006E, 0x006F, 0x0070, 0x0071, 0x0072, 0x0073, 0x0074,
        0x0075, 0x0076, 0x0077, 0x0078, 0x0079, 0x007A,

        // 英文标点符号
        0x0020,  // 空格
        0x0021,  // !
        0x0025,  // %
        0x0028,  // (
        0x0029,  // )
        0x002C,  // ,
        0x002D,  // -
        0x002E,  // .
        0x002F,  // /
        0x003A,  // :
        0x003B,  // ;
        0x003F,  // ?

        // 中文标点符号
        0x3001,  // 、
        0x3002,  // 。
        0xFF01,  // ！
        0xFF08,  // （
        0xFF09,  // ）
        0xFF0C,  // ，
        0xFF1A,  // ：
        0xFF1B,  // ；
        0xFF1F,  // ？

        // 其他符号
        0x2018, 0x2019, 0x201C, 0x201D, 0x2605, 0x2665, 0x26A1, 0x3010, 0x3011,

        // 游戏中使用的中文汉字
        0x4E00, 0x4E09, 0x4E2D, 0x4E3B, 0x4E4B, 0x4E50, 0x4E86, 0x4E8C, 0x4EBA, 0x4EE3, 0x4EFB,
        0x4F60, 0x4F7F, 0x4FDD, 0x503C, 0x505C, 0x5173, 0x5177, 0x51B7, 0x51C6, 0x51FA,
        0x51FB, 0x5200, 0x5203, 0x5206, 0x5229, 0x524D, 0x529B, 0x52A0, 0x52A8, 0x5319,
        0x5347, 0x5355, 0x5374, 0x53C1, 0x53D6, 0x53EC, 0x53F7, 0x5438, 0x5411, 0x547C,
        0x547D, 0x5524, 0x559C, 0x5668, 0x56DE, 0x578B, 0x58F9, 0x5907, 0x590D, 0x5931,
        0x59CB, 0x5B58, 0x5B9D, 0x5BB3, 0x5C31, 0x5E01, 0x5EA6, 0x5F00, 0x5F03, 0x5FA1,
        0x602A, 0x6062, 0x606D, 0x610F, 0x620F, 0x6210, 0x6211, 0x6240, 0x6280, 0x62A4,
        0x6309, 0x6392, 0x653B, 0x653E, 0x6548, 0x654C, 0x65A9, 0x65B0, 0x65B9, 0x65E0,
        0x65E5, 0x666F, 0x6682, 0x66B4, 0x6700, 0x6709, 0x6740, 0x675F, 0x6807, 0x683C,
        0x699C, 0x6B21, 0x6B66, 0x6C34, 0x6CD5, 0x6CE2, 0x6D3B, 0x6D88, 0x6E38, 0x6EE1,
        0x6F6E, 0x706B, 0x706D, 0x7075, 0x7269, 0x72C2, 0x751F, 0x7528, 0x7532, 0x77AC,
        0x7784, 0x7834, 0x786E, 0x79FB, 0x7A7A, 0x7B2C, 0x7B49, 0x7BB1, 0x7CBE, 0x7EA7,
        0x7ECF, 0x7ED3, 0x7EE7, 0x7EED, 0x7F6E, 0x80CC, 0x80DC, 0x80FD, 0x836F, 0x83DC,
        0x8840, 0x884C, 0x88AB, 0x88C5, 0x8981, 0x89D2, 0x8BA4, 0x8BBE, 0x8BD5, 0x8D25,
        0x8D30, 0x8D6B, 0x8DC3, 0x8DF3, 0x8F6E, 0x8F7D, 0x8FD4, 0x8FDE, 0x9000, 0x901A,
        0x901F, 0x9053, 0x91CD, 0x91CF, 0x91D1, 0x94A5, 0x952E, 0x95EA, 0x9632, 0x96BE,
        0x96F7, 0x97F3, 0x9A8C, 0x9AD8, 0x9B3C, 0x9B45, 0x9B49, 0x9B4D, 0x9B51, 0x9B54,
        0x9F20, 0x5927, 0x4E0D, 0x518D, 0x6591, 0x7EB9, 0x89C4, 0x5219, 0x4E0B, 0x9875, 0x529B,
        0x4E3B, 0x89D2, 0x751F, 0x5728, 0x6709, 0x5F88, 0x591A, 0x7684, 0x4E16, 0x754C,
        0x4F5C, 0x4E3A, 0x88AB, 0x592A, 0x9633, 0x9009, 0x4E2D, 0x7684, 0x4EBA, 0x8981,
        0x5728, 0x6218, 0x6597, 0x4E2D, 0x4E00, 0x6B65, 0x6B65, 0x53D8, 0x5F3A, 0x5B66,
        0x4E60, 0x62DB, 0x5F0F, 0x4E4B, 0x578B, 0x6253, 0x8D25, 0x4EE3, 0x8868, 0x7740,
        0x6700, 0x9AD8, 0x6218, 0x529B, 0x7684, 0x4E0A, 0x5F26, 0x9B3C, 0x53C1, 0x8D30,
        0x58F9, 0x4EE5, 0x53CA, 0x6700, 0x7EC8, 0x7684, 0x738B, 0x6280, 0x80FD, 0x4ECB,
        0x7ECD, 0x547C, 0x5438, 0x6CD5, 0x7EA7, 0x89E3, 0x9501, 0x6BCF, 0x65A9, 0x6740,
        0x4E00, 0x4E2A, 0x6062, 0x590D, 0x70B9, 0x751F, 0x547D, 0x503C, 0x4E00, 0x4E4B,
        0x578B, 0x6591, 0x7EB9, 0x5F00, 0x542F, 0x540E, 0x4F24, 0x5BB3, 0x589E, 0x52A0,
        0x500D, 0x6301, 0x7EED, 0x79D2, 0x4E8C, 0x4E4B, 0x578B, 0x96F7, 0x95EA, 0x4F7F,
        0x7528, 0x5411, 0x79FB, 0x52A8, 0x65B9, 0x77AC, 0x79FB, 0x50CF, 0x7D20, 0x4E09,
        0x4E4B, 0x578B, 0x8D6B, 0x5200, 0x6325, 0x52A8, 0x592A, 0x9633, 0x4E4B, 0x5203,
        0x9020, 0x6210, 0x5927, 0x91CF, 0x8303, 0x56F4, 0x4F24, 0x5BB3, 0x4F24, 0x4F34,
        0x654C, 0x4EBA, 0x4ECB, 0x7ECD, 0x8FD1, 0x6218, 0x523A, 0x5BA2, 0x9B3C, 0x7EA2,
        0x8272, 0x8FDC, 0x7A0B, 0x6CD5, 0x672F, 0x9B3C, 0x9EC4, 0x8272, 0x8FD1, 0x6218,
        0x6218, 0x58EB, 0x9B3C, 0x84DD, 0x8272, 0x8FDC, 0x7A0B, 0x7BAD, 0x672F, 0x9B3C,
        0x7EFF, 0x8272, 0x8FD1, 0x6218, 0x8D85, 0x5F3A, 0x9B3C, 0x7D2B, 0x8272, 0x8FDC,
        0x7A0B, 0x8D85, 0x5F3A, 0x9B3C, 0x6280, 0x80FD, 0x95EA, 0x907F, 0x8FD1, 0x6218,
        0x7206, 0x70B8, 0x9B3C, 0x7206, 0x70B8, 0x96C6, 0x6240, 0x6709, 0x80FD, 0x529B,
        0x4E8E, 0x4E00, 0x4F53, 0x7684, 0x9B3C, 0x738B, 0x8FFD, 0x8E2A, 0x6CD5, 0x7403,
    };
    font = LoadFontEx(fontPath,40, character_list, sizeof(character_list)/sizeof(character_list[0]));
}




//------------SoundManager-------------------
SoundManager* SoundManager::SoundManager_Singleton = nullptr;
SoundManager* SoundManager::getInstance()
{
    if (SoundManager_Singleton == nullptr) {
        SoundManager_Singleton = new SoundManager();
    }
    return SoundManager_Singleton;
}

SoundManager::SoundManager() : soundsLoaded(false)
{
    // 音频设备将在Window初始化后再初始化
}

void SoundManager::Initialize()
{

    if (!IsAudioDeviceReady()) {
        InitAudioDevice();
        //等待音频加载（1s）
        int waitCount = 0;
        while (!IsAudioDeviceReady() && waitCount < 100) {
            WaitTime(0.01);  // 等待10ms
            waitCount++;
        }
    }

    if (IsAudioDeviceReady()) {
        SetMasterVolume(1.0f);
    } else {
        // 如果音频设备初始化失败，则继续运行（静音模式）
        return;
    }

    LoadSounds();
}

SoundManager::~SoundManager()
{
    UnloadSounds();
    CloseAudioDevice();
}

// 辅助函数：尝试从多个路径加载音效
static Sound LoadSoundFromPaths(const char* filename) {
    const char* paths[] = {
        filename,
        "../sounds/",
    };

    const char* basename = filename;
    const char* lastSlash = strrchr(filename, '/');
    if (lastSlash) {
        basename = lastSlash + 1;
    }

    for (const char* basePath : paths) {
        char fullPath[256];
        if (strcmp(basePath, filename) == 0) {
            strncpy(fullPath, filename, sizeof(fullPath) - 1);
        } else {
            snprintf(fullPath, sizeof(fullPath), "%s%s", basePath, basename);
        }
        fullPath[sizeof(fullPath) - 1] = '\0';

        if (FileExists(fullPath)) {
            Sound s = LoadSound(fullPath);
            if (IsSoundValid(s)) {
                return s;
            }
        }
    }
    return Sound{};
}


void SoundManager::LoadSounds()
{
    if (!IsAudioDeviceReady()) {
        return;
    }

    soundWeaponHit = LoadSoundFromPaths("sounds/weapon_hit.wav");
    if (IsSoundValid(soundWeaponHit)) {
        SetSoundVolume(soundWeaponHit, 0.7f);
    }


    soundBossDeath = LoadSoundFromPaths("sounds/enemy_death.mp3");
    if (IsSoundValid(soundBossDeath)) {
        SetSoundVolume(soundBossDeath, 0.8f);
    }

    soundBubbleShot = LoadSoundFromPaths("sounds/bubble.wav");
    if (IsSoundValid(soundBubbleShot)) {
        SetSoundVolume(soundBubbleShot, 0.2f);
    }

    soundButtonClick = LoadSoundFromPaths("sounds/bc.mp3");
    if (IsSoundValid(soundButtonClick)) {
        SetSoundVolume(soundButtonClick, 0.8f);
    }

    soundGameLose = LoadSoundFromPaths("sounds/game_lose.wav");
    if (IsSoundValid(soundGameLose)) {
        SetSoundVolume(soundGameLose, 0.8f);
    }

    soundGameSuccess = LoadSoundFromPaths("sounds/game_success.mp3");
    if (IsSoundValid(soundGameSuccess)) {
        SetSoundVolume(soundGameSuccess, 0.8f);
    }

    soundExplosion = LoadSoundFromPaths("sounds/explosion.wav");
    if (IsSoundValid(soundExplosion)) {
        SetSoundVolume(soundExplosion, 0.9f);
    }

    soundBeAttacked = LoadSoundFromPaths("sounds/be_attack.wav");
    if (IsSoundValid(soundBeAttacked)) {
        SetSoundVolume(soundBeAttacked, 0.7f);
    }

    soundSkill_1 = LoadSoundFromPaths("sounds/skill_1.wav");
    if (IsSoundValid(soundSkill_1)) {
        SetSoundVolume(soundSkill_1, 0.7f);
    }

    soundSkill_2 = LoadSoundFromPaths("sounds/skill_2.wav");
    if (IsSoundValid(soundSkill_2)) {
        SetSoundVolume(soundSkill_2, 0.7f);
    }

    soundSkill_3 = LoadSoundFromPaths("sounds/skill_3.wav");
    if (IsSoundValid(soundSkill_3)) {
        SetSoundVolume(soundSkill_3, 0.8f);
    }

    soundTeleport_Boss = LoadSoundFromPaths("sounds/teleport_boss.wav");
    if (IsSoundValid(soundTeleport_Boss)) {
        SetSoundVolume(soundTeleport_Boss, 0.7f);
    }

    soundsLoaded = true;
}

void SoundManager::UnloadSounds()
{
    if (soundsLoaded && IsAudioDeviceReady()) {
        if (IsSoundValid(soundWeaponHit)) UnloadSound(soundWeaponHit);
        if (IsSoundValid(soundBossDeath)) UnloadSound(soundBossDeath);
        if (IsSoundValid(soundBubbleShot)) UnloadSound(soundBubbleShot);
        if (IsSoundValid(soundButtonClick)) UnloadSound(soundButtonClick);
        if (IsSoundValid(soundGameLose)) UnloadSound(soundGameLose);
        if (IsSoundValid(soundGameSuccess)) UnloadSound(soundGameSuccess);
        if (IsSoundValid(soundExplosion)) UnloadSound(soundExplosion);
        if (IsSoundValid(soundBeAttacked)) UnloadSound(soundBeAttacked);
        if (IsSoundValid(soundSkill_1)) UnloadSound(soundSkill_1);
        if (IsSoundValid(soundSkill_2)) UnloadSound(soundSkill_2);
        if (IsSoundValid(soundSkill_3)) UnloadSound(soundSkill_3);
        if (IsSoundValid(soundTeleport_Boss)) UnloadSound(soundTeleport_Boss);
    }
}


void SoundManager::PlayBeAttacked()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundBeAttacked)) {
        PlaySound(soundBeAttacked);
    }
}

void SoundManager::PlayWeaponHit()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundWeaponHit)) {
        PlaySound(soundWeaponHit);
    }
}

void SoundManager::PlayBossDeath()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundBossDeath)) {
        PlaySound(soundBossDeath);
    }
}

void SoundManager::PlayBubbleShot()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundBubbleShot)) {
        PlaySound(soundBubbleShot);
    }
}

void SoundManager::PlayButtonClick()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundButtonClick)) {
        PlaySound(soundButtonClick);
    }
}

void SoundManager::PlayGameLose()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundGameLose)) {
        PlaySound(soundGameLose);
    }
}

void SoundManager::PlayGameSuccess()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundGameSuccess)) {
        PlaySound(soundGameSuccess);
    }
}

void SoundManager::PlayExplosion()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundExplosion)) {
        PlaySound(soundExplosion);
    }
}

void SoundManager::PlaySkill_1()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundSkill_1)) {
        PlaySound(soundSkill_1);
    }
}

void SoundManager::PlaySkill_2()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundSkill_2)){
        PlaySound(soundSkill_2);
    }
}

void SoundManager::PlaySkill_3()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundSkill_3)){
        PlaySound(soundSkill_3);
    }
}

void SoundManager::PlayTeleport()
{
    if (!IsAudioDeviceReady()) return;
    if (soundsLoaded && IsSoundValid(soundTeleport_Boss)){
        PlaySound(soundTeleport_Boss);
    }
}

