#ifndef INDIVIDUAL_H
#define INDIVIDUAL_H

//----------------Include---------------
#include "Bubble.h"
#include "raylib.h"
#include "Window.h"
#include "Resource.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>

// 前向声明
class Window;
class Individual;
class enemy;
class weapon;
class player;
class bubble;
enum class bubbleType;
enum class enemyType;
int RandInt(int min, int max);


//-----------------Individual---------------------
//*抽象基类
//*定义了实体基本逻辑的属性与方法
//*运用到了template method
class Individual
{
    protected:
        float x,y;
        float blood,speed,power;
        float lastBeAttackedTime;
        bool isAttacked;

    public:

        Individual();
        virtual ~Individual();

        float getX() const{return x;};
        float getY() const{return y;};
        float getBlood() const{return blood;};
        float getSpeed() const{return speed;};
        float getPower() const{return power;};
        float getLastBeAttackedTime() const{return lastBeAttackedTime;};

        bool getIsAttacked() const{return isAttacked;};
        void setIsAttacked(bool flag){isAttacked = flag;};

        void update();
        virtual void move() = 0;
        void beAttacked(float p);
        bool isDie();
};

//-------------------weapon--------------------
//*武器类
//*与玩家类相配合，实现攻击逻辑
class weapon
{
private:
    float x, y, speed;
    float angle;
    player* _player;
    float range;
    // skill4 相关
    bool is_skill_4_active = false;
    float skill_4_start_angle = 0.0f;
    float skill_4_rotation_progress = 0.0f;

public:
    weapon();
    ~weapon(){};
    void setPlayer(player* p) { _player = p; }
    //基本
    float getX() const{ return x;}
    float getY() const{ return y;}
    float getAngle() const { return angle; }
    float getRange() const { return range; }

    void update();

    //升级相关
    void upSpeed(int level);
    //skill4
    bool getIsSkill4Active() const { return is_skill_4_active; }
    float getSkill4Range() const;
    void startSkill4();
    void updateSkill4();
};

//-------------player------------------
//*玩家类
//*负责玩家的逻辑实现
class player :public Individual
{
    private:
        friend class IndividualManager;

        SoundManager* _soundManager = nullptr;  //技能音效触发在player类中
        std::vector<enemy> enemies;
        weapon _weapon;

        float fontsize;
        float bloodMax;
        //经验相关
        int level;
        int experience;
        int experienceMax;
        //skill2 相关
        bool is_skill_2_active = false;
        bool is_skill_2_cooling_down = false;
        float skill_2_start_time;
        float skill_2_cool_down_end_time = 0;
        float base_power_before_skill;
        //skill3 相关
        bool is_skill_3_cooling_down = false;
        float skill_3_cool_down_end_time = 0;
        //skill4 相关
        bool is_skill_4_cooling_down = false;
        float skill_4_cool_down_end_time = 0;

    public:
        player();
        ~player();
        weapon& getWeapon() {return _weapon;}
        float getFontSize() const{return fontsize;}
        float getLevel() const{return level;}
        float getExperience() const{return experience;}
        float getExperienceMax() const{return experienceMax;}
        float getBloodMax() const{return bloodMax;}

        void setSoundManager(SoundManager* soundManager){_soundManager = soundManager;};

        void move() override;

        //---level---
        void upExperience(int exp);
        void upLevel();

        //---skill---
        void skill_update();
        void skill_1_vampire();
        void skill_2_violence();
        void skill_3_blink();
        void skill_4_big_sword();
        float getSkill_2EndTime() const{return skill_2_cool_down_end_time;}
        bool getIsSkill_2Active() const{return is_skill_2_active;}
        float getSkill_3EndTime() const{return skill_3_cool_down_end_time;}
        float getSkill_4EndTime() const{return skill_4_cool_down_end_time;}


};

//------------enemy--------------------
//*敌人种类
enum class enemyType
{
    chi = 0,
    mei = 1,
    wang = 2,
    liang = 3,
    boss_level_3 = 4,
    boss_level_5 = 5,
    boss_level_8 = 6,
    boss_level_10 = 7,
    boss_none = 8
};

//*敌人类
//*负责敌人的基本逻辑实现
class enemy :public Individual
{
    private:
        friend class IndividualManager;

        player* _player;
        bubble _bubble;

        enemyType type = enemyType::chi;
        int exp;

    protected:
        void setType(enemyType t){type = t;}
        enemy(const enemyType& _t);

    public:
        enemy();
        enemyType getType() const {return type;};
        void inputPlayer(player* p){_player = p;};
        player* getPlayer(){return _player;};
        bubble& getBubble(){return _bubble;}

        void move() override;
        int getExp() const{return exp;}

};

//-------------------boss------------------------------
//*Boss类
//*负责Boss的基本逻辑实现
class boss :public enemy
{
    private:
        // level8 爆炸技能相关
        float explosion_last_time = 0.0f;
        float explosion_cooldown = 5.0f;
        float explosion_warning_duration = 3.0f;
        bool is_exploding = false;
        float explosion_start_time = 0.0f;
        float explosion_damage = 60.0f;
        float explosion_range = 200.0f;
        bool explosion_damage_dealt = false;
        
        // level10 bubble技能相关
        std::vector<bubble> level10_bubbles;
        float bubble_skill_last_time = 0.0f;
        float bubble_skill_cooldown = 8.0f;
        
        // level5 teleport技能冷却
        float last_teleport_time = 0.0f;
        float teleport_cooldown = 4.0f;

        SoundManager* _soundManager = nullptr;   //Boss技能音效在Boss类中触发
        
    public:
        boss(){};
        boss(enemyType t);
        void setSound(SoundManager* sm) {_soundManager = sm;}

        void teleport();
        void updateExplosionSkill();
        void updateBubbleSkill();
        Color getBossColor() const;
        bool isExploding() const { return is_exploding; }
        float getExplosionRange() const { return explosion_range; }
        float getExplosionDamage() const { return explosion_damage; }
        float getExplosionStartTime() const { return explosion_start_time; }
        float getExplosionWarningDuration() const { return explosion_warning_duration; }
        bool getExplosionDamageDealt() const { return explosion_damage_dealt; }
        void setExplosionDamageDealt(bool dealt) { explosion_damage_dealt = dealt; }
        std::vector<bubble>& getLevel10Bubbles() { return level10_bubbles; }
        float getBloodMax() const;
        bool canTeleport() const;


};

//------------------IndividualManager--------------------
//*实体管理类<singleton>
//*负责各实体的生命周期，帮助检测相互的攻击逻辑
class IndividualManager
{
    private:
        IndividualManager(){initializeEntities();}
        ~IndividualManager(){};
        IndividualManager& operator=(const IndividualManager&) = delete;
        IndividualManager(const IndividualManager&) = delete;
        static IndividualManager* IndividualManager_Singleton;

        Window* _Window_Singleton = nullptr;
        SoundManager* _SoundManager_Singleton = nullptr;
        player _player;
        std::vector<enemy> enemies;
        boss _boss;

        //enemy刷新相关
        float refreshTime = 3.0f;
        float lastRefreshTime = 0.0f;
        float bossTime = 0.0f;
        bool bossNeedRefresh = false;
        bool isBoss = false;
        //success相关
        bool isWin = false;

        void initializeEntities();

    public:
        static IndividualManager* getInstance();
        //---基本函数---
        player& getPlayer() { return _player; }
        std::vector<enemy>& getEnemies() { return enemies; }
        boss& getBoss() { return _boss; }
        bool getIsBoss(){return isBoss;}
        bool getIsWin() const{return isWin;}

        //---刷新---
        void refreshEnemy();
        void earseEnemies();

        void refreshBoss();
        void refreshBossHelp(const enemyType& _t);
        void earseBossHelp();

        void update();

        //---伤害---
        void playerBeAttacked();
        void enemyBeAttacked();
        void bossBeAttack();
        
        //---碰撞检测辅助函数---
        Vector2 getCharacterCenter(float x, float y, float fontsize) const;
        float getCharacterRadius(float fontsize) const;
        
        //---重置---
        void resetGame();
        
        //---设置Window指针---
        void setWindow(Window* window) { _Window_Singleton = window; }

        //---设置SoundManager指针---
        void setSoundManager(SoundManager* soundManager) { _SoundManager_Singleton = soundManager; }

};



#endif //INDIVIDUAL_H