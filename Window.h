#ifndef GHOSTBANE_WINDOW_H
#define GHOSTBANE_WINDOW_H

//---------------------Include-----------------------
#include "raylib.h"
#include "Resource.h"
#include "Individual.h"
#include <vector>
#include "Window.h"

// 前向声明
class Game;
class IndividualManager;
enum class enemyType;
class ParticleSystem;


enum class GameCondition
{
    startMenu = 0,
    gaming = 1,
    pause = 2,
    lose = 3,
    success = 4,
    rule = 5
};

//-----------------------Window-----------------------
//*窗口类<singleton>
//*可视化窗口的绘制逻辑（由于架构问题一些游戏整体逻辑的实现也实现在此）
class Window
{
    private:
        Window();
        Window& operator=(const Window&) = delete;
        Window(const Window&) = delete;
        static Window* Window_Singleton;

        Chinese_Font* _Font_Singleton = nullptr;
        IndividualManager* _IndividualManager_Singleton = nullptr;
        ParticleSystem* _ParticleSystem = nullptr;
        SoundManager* _SoundManager_Singleton = nullptr;

        GameCondition _gameCondition = GameCondition::startMenu;

        // 特效触发标记
        bool lastPlayerIsAttacked = false;
        bool lastPlayerIsDead = false;
        float lastSkill2Time = 0.0f;
        float lastSkill3Time = 0.0f;
        float lastSkill4Time = 0.0f;

        // rule页面
        int ruleCurrentPage = 0;
        static const int ruleTotalPages = 3;

        //sound->用于确保每次进入lose和success都触发音效
        bool isplay = false;

    public:
        static Window* getInstance();
        void Window_update();
        void resetGame();  // 重置游戏

        //------startMenu------
        void condition_startMenu(Font f);

        //------gaming--------
            //--总函数--
        void condition_gaming(Font f);
            //--绘画各Individual或Weapon--
        void draw_player(Font f);
        void draw_weapon(Font f);
        void draw_enemies(Font f);
        void draw_bubble();
        void draw_boss(Font f);
            //--UI信息
        void draw_player_info(Font f);
        void draw_boss_blood(Font f);
        void drawHealthBar(float x, float y, float width, float height, float current, float max, Color color, Color bgColor);
        void drawExperienceBar(float x, float y, float width, float height, float current, float max, Color color, Color bgColor);
            //粒子特效
        void draw_particles();
        void update_particle_effects();
        void triggerEnemyDeathEffect(Vector2 position, enemyType type);
        void triggerBossDeathEffect(Vector2 position);

        //------rule-------
        void condition_rule(Font f);

        //-------pause----------
        void condition_pause(Font f);

        //-------success----------
        void condition_success(Font f);

        //-------lose----------
        void condition_lose(Font f);

};


//-----------------------Particle System-----------------------
//*特效系统类
//*负责粒子特效的实现
struct Particle
{
    Vector2 position;
    Vector2 velocity;
    float lifetime;
    float maxLifetime;
    Color color;
    float size;
    bool isActive;
};

class ParticleSystem
{
private:
    ParticleSystem();
    ParticleSystem& operator=(const ParticleSystem&) = delete;
    ParticleSystem(const ParticleSystem&) = delete;
    static ParticleSystem* ParticleSystem_Singleton;

    std::vector<Particle> particles;
    static const int MAX_PARTICLES = 1000;

public:
    static ParticleSystem* getInstance();

    void update();
    void draw();
    void emit(Vector2 position, int count, Color color, float speed, float lifetime, float size);
    void emitExplosion(Vector2 position, int count, Color color, float speed, float lifetime);
    void emitSkill(Vector2 position, Color color, float radius);
    void clear();
};


#endif //GHOSTBANE_WINDOW_H