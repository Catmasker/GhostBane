#include "Bubble.h"

//-----------------bubble--------------------
bubble::bubble()
{
    x = 0; y = 0; dir_x = 0; dir_y = 0;
    speed = 1.0f;
    power = 5;
    color = BLACK;
    type = bubbleType::none;
    lastShotTime = 0.0f;
    ShotCoolDown = 0.0f;
    spawnTime = 0.0f;
    lifetime = 0.0f;
    isActive = false;
}

bubble::bubble(bubbleType t)
{
    x = 0; y = 0; dir_x = 0; dir_y = 0;
    type = t;
    lastShotTime = 0.0f;
    spawnTime = 0.0f;
    lifetime = 0.0f;
    isActive = false;
    switch (t)
    {
    case bubbleType::bubble_liang:color = GREEN;speed =10;power = 10;ShotCoolDown = 10.0;;break;
    case bubbleType::bubble_mei:color = YELLOW;speed =5;power = 20 ;ShotCoolDown = 5;;break;
    case bubbleType::bubble_boss:color = PURPLE;speed =15;power = 30 ;ShotCoolDown = 3.0;break;
    case bubbleType::bubble_boss_level10:color = RED;speed = 3 ;power = 25;ShotCoolDown = 0.0f;lifetime = 5.0f;isActive = true;break;
    default: color = BLACK; speed = 1.0f; power = 5; type = bubbleType::none; break;
    }
}

bool bubble::update(float current_x,float current_y,float player_x,float player_y)
{
    float now = GetTime();
    if (now - lastShotTime >= ShotCoolDown)
    {
        x = current_x;
        y = current_y;
        lastShotTime = now;

        float dx = player_x - x;
        float dy = player_y - y;
        float distance = std::hypot(dx, dy);

        if (distance <= 0.001f) return false;
        dir_x = dx / distance;
        dir_y = dy / distance;

        return true;
    }
    else
    {
        move(dir_x,dir_y);
        return false;
    }
}

void bubble::move(float dir_x,float dir_y)
{
    x += dir_x * speed;
    y += dir_y * speed;
}

void bubble::updateTracking(float player_x, float player_y)
{
    if (type == bubbleType::bubble_boss_level10 && isActive) {
        float dx = player_x - x;
        float dy = player_y - y;
        float distance = std::hypot(dx, dy);

        if (distance > 0.001f) {
            dir_x = dx / distance;
            dir_y = dy / distance;
        }

        move(dir_x, dir_y);
    }
}

bool bubble::isExpired() const
{
    if (type == bubbleType::bubble_boss_level10 && lifetime > 0.0f) {
        float now = GetTime();
        return (now - spawnTime >= lifetime);
    }
    return false;
}