#ifndef GHOSTBANE_WEAPON_H
#define GHOSTBANE_WEAPON_H
#include "raylib.h"
#include <cmath>

//*子弹种类
enum class bubbleType
{
    bubble_mei = 0,
    bubble_liang = 1,
    bubble_boss = 2,
    bubble_boss_level10 = 3,
    none = 4
};


//--------------bubble--------------------
//*子弹类
//*配合敌人类和Boss类实现远程攻击逻辑
class bubble
{
private:
    float x,y,speed,power,dir_x,dir_y;
    bubbleType type;
    Color color;
    float lastShotTime;
    float ShotCoolDown;
    //用于level10Boss
    float spawnTime;
    float lifetime;
    bool isActive;
public:
    bubble();
    bubble(bubbleType t);
    float getX() const{return x;};
    float getY() const{return y;};
    bubbleType getType() const{return type;};
    Color getColor() const{return color;};
    float getSpeed() const{return speed;};
    float getPower() const{return power;};
    bool getIsActive() const{return isActive;};
    void setIsActive(bool active){isActive = active;};
    void setPosition(float px, float py){x = px; y = py;};
    void setSpawnTime(float time){spawnTime = time;};

    bool update(float current_x,float current_y,float player_x,float player_y);
    void updateTracking(float player_x, float player_y);
    void move(float target_x,float target_y);
    bool isExpired() const;

};




#endif //GHOSTBANE_WEAPON_H