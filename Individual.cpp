#include "Individual.h"

//-------------------weapon--------------------
weapon::weapon(){angle = 0.0f; speed = 0.05f; range = 20.0f; x = 0; y = 0;}

void weapon::update()
{
    if (_player == nullptr) return;

    if (is_skill_4_active) {
        updateSkill4();
        return;
    }

    angle += speed;
    if (angle >= 2 * PI) angle -= 2 * PI;

    int level = _player->getLevel();
    float weapon_len;
    if (level >= 8) weapon_len = 4 * 25.0f;
    else if (level >= 6) weapon_len = 3 * 25.0f;
    else if (level >= 4) weapon_len = 2 * 25.0f;
    else weapon_len = 1 * 25.0f;

    range = weapon_len / 2.0f + 15.0f;

    float base_dist = 40.0f;
    float center_dist = base_dist + weapon_len / 2.0f;
    x = _player->getX() + cosf(angle) * center_dist;
    y = _player->getY() + sinf(angle) * center_dist;
}

void weapon::startSkill4()
{
    is_skill_4_active = true;
    skill_4_start_angle = angle;
    skill_4_rotation_progress = 0.0f;
}

void weapon::updateSkill4()
{
    if (_player == nullptr) {
        is_skill_4_active = false;
        return;
    }

    float rotation_speed = 0.08f;
    skill_4_rotation_progress += rotation_speed;

    if (skill_4_rotation_progress >= 1.0f) {
        is_skill_4_active = false;
        skill_4_rotation_progress = 0.0f;
        angle = skill_4_start_angle + 2 * PI;
        if (angle >= 2 * PI) angle -= 2 * PI;
        return;
    }

    angle = skill_4_start_angle + skill_4_rotation_progress * 2 * PI;
    if (angle >= 2 * PI) angle -= 2 * PI;

    // skill4 六字刀 参数
    float big_sword_len = 6 * 25.0f;
    range = big_sword_len / 2.0f + 20.0f;

    float base_dist = 40.0f;
    float center_dist = base_dist + big_sword_len / 2.0f;
    x = _player->getX() + cosf(angle) * center_dist;
    y = _player->getY() + sinf(angle) * center_dist;
}

float weapon::getSkill4Range() const
{
    if (is_skill_4_active) {
        float big_sword_len = 6 * 25.0f;
        return big_sword_len / 2.0f + 20.0f;
    }
    return range;
}

void weapon::upSpeed(int level)
{
    speed = 0.05f + static_cast<float>(level-1) * 0.02f;
}


//-------------------Individual------------------------
Individual::Individual(){x = 0.0f;y = 0.0f;blood = 100.0f;speed = 1.0f;power = 5.0f;lastBeAttackedTime = 0.0f;isAttacked = false;}
Individual::~Individual(){}

//template method
void Individual::update()
{
    move();
}

bool Individual::isDie()
{
    if (blood <= 0) return 1;
    return 0;
}

void Individual::beAttacked(float p)
{
    blood -= p;
    if (blood < 0) blood = 0;
}


//-------------------IndividualManager------------------------
IndividualManager* IndividualManager::IndividualManager_Singleton = nullptr;
IndividualManager* IndividualManager::getInstance()
{
    if (IndividualManager_Singleton == nullptr) IndividualManager_Singleton = new IndividualManager();
    return IndividualManager_Singleton;
}

void IndividualManager::resetGame()
{
    initializeEntities();
    isBoss = false;
    isWin = false;
}

void IndividualManager::initializeEntities()
{
    _player = player();
    _player.setSoundManager(SoundManager::getInstance());
    enemies.clear();
    _boss = boss(enemyType::boss_none);
    _boss.inputPlayer(&_player);
    _player._weapon.setPlayer(&_player);
}

void IndividualManager::refreshEnemy()
{
    float now = GetTime();
    float refreshCoolDown = 5.0f ;
    if (_player.getLevel() <= 3 ){refreshCoolDown = 6 - (_player.getLevel()-1);}
    else if (_player.getLevel() <= 6 && _player.getLevel() > 3){refreshCoolDown = 2.0f;}
    else refreshCoolDown = 1.0f;

    if (now - lastRefreshTime >= refreshCoolDown)
    {
        enemy newEnemy;
        newEnemy.inputPlayer(&_player);
        enemies.push_back(newEnemy);
        lastRefreshTime = now;
    }
}

void IndividualManager::earseEnemies()
{
    for (auto it = enemies.begin(); it != enemies.end(); )
    {
        if (it -> isDie())
        {
            // 为了在删除之前触发死亡特效
            if (_Window_Singleton != nullptr) {
                Vector2 enemyPos = {it->getX() + 15.0f, it->getY() + 15.0f};
                _Window_Singleton->triggerEnemyDeathEffect(enemyPos, it->getType());
            }
            
            it -> getPlayer()->upExperience(it->getExp());
            it -> getPlayer()->skill_1_vampire();
            it = enemies.erase(it);
        }
        else{it++;}
    }
}

void IndividualManager::refreshBossHelp(const enemyType& _t)
{
    _boss = boss(_t);
    _boss.inputPlayer(&_player);
}

void IndividualManager::earseBossHelp()
{
    if (_boss.isDie())
    {
        // 为了在删除之前触发死亡特效
        if (_Window_Singleton != nullptr) {
            float bossCenterX = _boss.getX() + 25.0f;
            float bossCenterY = _boss.getY() + 25.0f;
            Vector2 bossPos = {bossCenterX, bossCenterY};
            _Window_Singleton->triggerBossDeathEffect(bossPos);
        }
        
        if (_boss.getType() == enemyType::boss_level_10)
        {
            _boss = boss(enemyType::boss_none);
            isBoss = false;
            isWin = true;
        }
        else
        {
            _boss.getPlayer()->upExperience(_boss.getExp());
            _boss.getPlayer()->skill_1_vampire();
            _boss = boss(enemyType::boss_none);
            isBoss = false;
        }
    }
}

void IndividualManager::refreshBoss()
{
    float now = GetTime();
    // Level 3 boss
    if ((_player.getLevel() >= 3 && _player.getLevel() <= 5) && bossNeedRefresh == false && isBoss == false)
    {
        bossNeedRefresh = true;
        bossTime = now;
    }

    if ((_player.getLevel() >= 3 && _player.getLevel() <= 5) && bossNeedRefresh == true && isBoss == false && (now - bossTime) >= 10.0f)
    {
        refreshBossHelp(enemyType::boss_level_3);
        bossNeedRefresh = false;
        isBoss = true;
    }

    // Level 6 boss
    if (_player.getLevel() == 6 && bossNeedRefresh == false && isBoss == false)
    {
        bossNeedRefresh = true;
        bossTime = now;
    }

    if (_player.getLevel() == 6 &&  bossNeedRefresh == true && isBoss == false && now-bossTime >= 10.0f)
    {
        refreshBossHelp(enemyType::boss_level_5);
        bossNeedRefresh = false;
        isBoss = true;
    }

    // Level 8 boss
    if (_player.getLevel() == 8 && bossNeedRefresh == false && isBoss == false)
    {
        bossNeedRefresh = true;
        bossTime = now;
    }

    if (_player.getLevel() == 8 &&  bossNeedRefresh == true && isBoss == false && now-bossTime >= 10.0f)
    {
        refreshBossHelp(enemyType::boss_level_8);
        bossNeedRefresh = false;
        isBoss = true;
    }

    // Level 10 boss
    if (_player.getLevel() == 10 && bossNeedRefresh == false && isBoss == false)
    {
        bossNeedRefresh = true;
        bossTime = now;
    }

    if (_player.getLevel() == 10 &&  bossNeedRefresh == true && isBoss == false && now-bossTime >= 15.0f)
    {
        refreshBossHelp(enemyType::boss_level_10);
        bossNeedRefresh = false;
        isBoss = true;
    }
}


    //---碰撞检测辅助函数---
Vector2 IndividualManager::getCharacterCenter(float x, float y, float fontsize) const
{
    float charSize = fontsize * 0.8f;
    return {x + charSize * 0.5f, y + charSize * 0.5f};
}

float IndividualManager::getCharacterRadius(float fontsize) const
{
    return fontsize * 0.4f;
}

    //---伤害---
void IndividualManager::playerBeAttacked() {
    float now = GetTime();
    float player_fontsize = _player.getFontSize();
    if (_player.getIsAttacked()) {
        player_fontsize = player_fontsize * 4.0f / 3.0f;
    }
    Vector2 player_center = getCharacterCenter(_player.getX(), _player.getY(), player_fontsize);
    float player_radius = getCharacterRadius(player_fontsize);

    // 爆炸技能伤害检测
    if ((_boss.getType() == enemyType::boss_level_8 || _boss.getType() == enemyType::boss_level_10) && _boss.isExploding()) {
        float elapsed = now - _boss.getExplosionStartTime();
        float warning_duration = _boss.getExplosionWarningDuration();

        if (elapsed >= warning_duration && elapsed < warning_duration + 0.1f && !_boss.getExplosionDamageDealt()) {
            float boss_fontsize = 50.0f;
            if (_boss.getIsAttacked()) {
                boss_fontsize = 60.0f;
            }
            Vector2 boss_center = getCharacterCenter(_boss.getX(), _boss.getY(), boss_fontsize);
            float distance = hypot((player_center.x - boss_center.x), (player_center.y - boss_center.y));
            if (distance <= _boss.getExplosionRange()) {
                _boss.setExplosionDamageDealt(true);  // 标记已造成伤害
                _player.beAttacked(_boss.getExplosionDamage());
                _SoundManager_Singleton->PlayBeAttacked();
                _player.isAttacked = true;
            }
        }
    }

    // Boss近战攻击检测
    if (isBoss) {
        float boss_fontsize = 50.0f;
        if (_boss.getIsAttacked()) {
            boss_fontsize = 60.0f;
        }
        Vector2 boss_center = getCharacterCenter(_boss.getX(), _boss.getY(), boss_fontsize);
        float boss_radius = getCharacterRadius(boss_fontsize);
        float distance = hypot((player_center.x - boss_center.x), (player_center.y - boss_center.y));
        if (distance <= (player_radius + boss_radius) && now - _player.lastBeAttackedTime >= 1.0f)
        {
            _player.beAttacked(_boss.getPower());
            _player.lastBeAttackedTime = now;
            _SoundManager_Singleton->PlayBeAttacked();
            _player.isAttacked = true;
        }
    }

    // level6 Boss bubble伤害检测
    if (_boss.getBubble().getType() == bubbleType::bubble_boss) {
        float bubble_radius = 8.0f;  // bubble半径
        Vector2 bubble_pos = {_boss.getBubble().getX(), _boss.getBubble().getY()};
        float distance = hypot((player_center.x - bubble_pos.x), (player_center.y - bubble_pos.y));
        if (distance <= (player_radius + bubble_radius) && now - _player.lastBeAttackedTime >= 0.2f)
        {
            _player.beAttacked(_boss.getBubble().getPower());
            _player.lastBeAttackedTime = now;
            _SoundManager_Singleton->PlayBeAttacked();
            _player.isAttacked = true;
        }
    }
    
    // level10 boss的bubble伤害检测
    if (_boss.getType() == enemyType::boss_level_10) {
        float bubble_radius = 6.0f;  // level10 bubble半径
        for (auto it = _boss.getLevel10Bubbles().begin(); it != _boss.getLevel10Bubbles().end(); ) {
            if (it->getIsActive() && !it->isExpired()) {
                Vector2 bubble_pos = {it->getX(), it->getY()};
                float bubble_distance = hypot((player_center.x - bubble_pos.x), (player_center.y - bubble_pos.y));
                if (bubble_distance <= (player_radius + bubble_radius) && now - _player.lastBeAttackedTime >= 0.2f) {
                    _player.beAttacked(it->getPower());
                    _player.lastBeAttackedTime = now;
                    _SoundManager_Singleton->PlayBeAttacked();
                    _player.isAttacked = true;
                    // bubble击中player后消失
                    it->setIsActive(false);
                    it = _boss.getLevel10Bubbles().erase(it);
                } else {
                    ++it;
                }
            } else {
                ++it;
            }
        }
    }

    // Enemy近战和bubble攻击检测
    for (auto it = enemies.begin(); it != enemies.end(); ++it) {
        float enemy_fontsize = 30.0f;
        if (it->getIsAttacked()) {
            enemy_fontsize = 40.0f;
        }
        Vector2 enemy_center = getCharacterCenter(it->getX(), it->getY(), enemy_fontsize);
        float enemy_radius = getCharacterRadius(enemy_fontsize);
        
        // Enemy近战
        float distance = hypot((player_center.x - enemy_center.x), (player_center.y - enemy_center.y));
        if (distance <= (player_radius + enemy_radius) && now - _player.lastBeAttackedTime >= 1.0f) {
            _player.beAttacked(it->getPower());
            _player.lastBeAttackedTime = now;
            _SoundManager_Singleton->PlayBeAttacked();
            _player.isAttacked = true;
            break;
        }
        // Enemy bubble
        else if ((it->getBubble().getType() == bubbleType::bubble_mei || it->getBubble().getType() == bubbleType::bubble_liang)) {
            float bubble_radius = 5.0f;
            Vector2 bubble_pos = {it->getBubble().getX(), it->getBubble().getY()};
            float bubble_distance = hypot((player_center.x - bubble_pos.x), (player_center.y - bubble_pos.y));
            if (bubble_distance <= (player_radius + bubble_radius) && now - _player.lastBeAttackedTime >= 0.2f)
            {
                _player.beAttacked(it->getBubble().getPower());
                _player.lastBeAttackedTime = now;
                _SoundManager_Singleton->PlayBeAttacked();
                _player.isAttacked = true;
                break;
            }
        }
    }
}

void IndividualManager::enemyBeAttacked()
{
    float now = GetTime();
    float weapon_x = _player._weapon.getX();
    float weapon_y = _player._weapon.getY();
    float attack_range = _player._weapon.getRange();
    
    // skill4
    float damage_multiplier = 1.0f;
    if (_player._weapon.getIsSkill4Active()) {
        attack_range = _player._weapon.getSkill4Range();
        damage_multiplier = 5.0f;
    }
    
    Vector2 weapon_pos = {weapon_x, weapon_y};
    
    for (auto& enemy : enemies)
    {
        float enemy_fontsize = 30.0f;
        if (enemy.getIsAttacked()) {
            enemy_fontsize = 40.0f;
        }
        Vector2 enemy_center = getCharacterCenter(enemy.getX(), enemy.getY(), enemy_fontsize);
        float enemy_radius = getCharacterRadius(enemy_fontsize);
        float distance = hypot((weapon_pos.x - enemy_center.x), (weapon_pos.y - enemy_center.y));
        
        if (distance <= (attack_range + enemy_radius) && now - enemy.lastBeAttackedTime >= 0.5f)
        {
            enemy.beAttacked(_player.getPower() * damage_multiplier);
            enemy.lastBeAttackedTime = now;
            enemy.isAttacked = true;
            if (_SoundManager_Singleton != nullptr) {
                _SoundManager_Singleton->PlayWeaponHit();
            }
        }
    }
    
    // 检测level10 boss的bubble是否被weapon打掉
    if (isBoss && _boss.getType() == enemyType::boss_level_10) {
        float bubble_radius = 6.0f;
        for (auto it = _boss.getLevel10Bubbles().begin(); it != _boss.getLevel10Bubbles().end(); ) {
            if (it->getIsActive() && !it->isExpired()) {
                Vector2 bubble_pos = {it->getX(), it->getY()};
                float bubble_distance = hypot((weapon_pos.x - bubble_pos.x), (weapon_pos.y - bubble_pos.y));
                if (bubble_distance <= (attack_range + bubble_radius)) {
                    // bubble被weapon打掉
                    it->setIsActive(false);
                    it = _boss.getLevel10Bubbles().erase(it);
                } else {
                    ++it;
                }
            } else {
                ++it;
            }
        }
    }
}

void IndividualManager::bossBeAttack()
{
    if (!isBoss) return;
    
    float now = GetTime();
    float weapon_x = _player._weapon.getX();
    float weapon_y = _player._weapon.getY();
    float attack_range = _player._weapon.getRange();
    
    // skill4
    float damage_multiplier = 1.0f;
    if (_player._weapon.getIsSkill4Active()) {
        attack_range = _player._weapon.getSkill4Range();
        damage_multiplier = 5.0f;
    }
    
    Vector2 weapon_pos = {weapon_x, weapon_y};
    float boss_fontsize = 50.0f;
    if (_boss.getIsAttacked()) {
        boss_fontsize = 60.0f;
    }
    Vector2 boss_center = getCharacterCenter(_boss.getX(), _boss.getY(), boss_fontsize);
    float boss_radius = getCharacterRadius(boss_fontsize);
    float distance = hypot((weapon_pos.x - boss_center.x), (weapon_pos.y - boss_center.y));
    
    if (distance <= (attack_range + boss_radius) && now - _boss.lastBeAttackedTime >= 0.5f)
    {
        _boss.beAttacked(_player.getPower() * damage_multiplier);
        _boss.lastBeAttackedTime = now;
        _boss.isAttacked = true;
        if (_SoundManager_Singleton != nullptr) {
            _SoundManager_Singleton->PlayWeaponHit();
        }
        if (_boss.getType() == enemyType::boss_level_5 || _boss.getType() == enemyType::boss_level_10)
        {
            _boss.teleport();
        }
    }
}

void IndividualManager::update()
{
    if (isBoss) {
        _boss.updateExplosionSkill();
        _boss.updateBubbleSkill();
    }
    
    playerBeAttacked();
    enemyBeAttacked();
    bossBeAttack();
    earseEnemies();
    earseBossHelp();
}


//-----------------player-------------------
player::player():_weapon(){x = 600; y = 450; blood = 100; speed = 2; power = 10;level = 1;experience = 0;experienceMax = 5 ;fontsize=30;bloodMax = 100;}

player::~player(){}

void player::move()
{
    if (IsKeyDown(KEY_UP) && y >= 0) { y = y - speed; }
    if (IsKeyDown(KEY_DOWN) && y <= 870) { y = y + speed; }
    if (IsKeyDown(KEY_LEFT) && x >= 0) { x = x - speed; }
    if (IsKeyDown(KEY_RIGHT) && x <= 1170) { x = x + speed; }
}

void player::upExperience(int exp)
{
    experience += exp;
    if (experience  >= experienceMax && level < 10)
    {
        upLevel();
        experience = 0;
    }
    else if (experience+exp >= experienceMax && level == 10){experience = experienceMax;}
}

void player::upLevel()
{
    if (level < 10)
    {
        level++;
        experienceMax = 5 + 10*(level-1);
        speed = 2 + static_cast<float>(level-1)/4;
        power = 10 + (level-1) * 5;
        fontsize = 30 + 2.5 * (level-1);
        bloodMax = 100 + (level-1) * 10;
        if (blood + 20 > bloodMax ) blood = bloodMax;
        else blood = blood + 20;
        getWeapon().upSpeed(level);
    }
}

void player::skill_1_vampire()
{
    if (blood + 5 > bloodMax && level >= 3) blood = bloodMax;
    else if (level >= 3) blood = blood + 5;
    else return;
}

void player::skill_2_violence()
{
    float now = GetTime();

    if (level >= 4 && IsKeyDown(KEY_Z) && !is_skill_2_active && !is_skill_2_cooling_down) {
        is_skill_2_active = true;
        _soundManager->PlaySkill_1();
        skill_2_start_time = now;
        base_power_before_skill = power;
    }

    if (is_skill_2_active) {
        float elapsed = now - skill_2_start_time;
        if (elapsed < 5.0f) {
            float power_increase = 40.0f + 10.0f * (level - 1);
            power = base_power_before_skill + power_increase;
        } else {
            power = base_power_before_skill;
            is_skill_2_active = false;
            is_skill_2_cooling_down = true;
            skill_2_cool_down_end_time = now + 10;
        }
    }

    if (is_skill_2_cooling_down) {
        if (now >= skill_2_cool_down_end_time) {
            is_skill_2_cooling_down = false;
        }
    }
}

void player::skill_3_blink()
{
    float now = GetTime();

    bool is_moving = false;
    float dir_x = 0.0f;
    float dir_y = 0.0f;
    
    if (IsKeyDown(KEY_UP)) {
        dir_y = -1.0f;
        is_moving = true;
    }
    if (IsKeyDown(KEY_DOWN)) {
        dir_y = 1.0f;
        is_moving = true;
    }
    if (IsKeyDown(KEY_LEFT)) {
        dir_x = -1.0f;
        is_moving = true;
    }
    if (IsKeyDown(KEY_RIGHT)) {
        dir_x = 1.0f;
        is_moving = true;
    }

    if (level >= 5 && is_moving && IsKeyPressed(KEY_X) && !is_skill_3_cooling_down) {
        _soundManager->PlaySkill_2();
        float distance = std::hypot(dir_x, dir_y);
        if (distance > 0.001f) {
            dir_x /= distance;
            dir_y /= distance;
        } else {
            dir_x = 0.0f;
            dir_y = -1.0f;
        }

        float blink_distance = 200.0f;
        float new_x = x + dir_x * blink_distance;
        float new_y = y + dir_y * blink_distance;
        
        // 边界限制
        new_x = std::max(0.0f, std::min(1170.0f, new_x));
        new_y = std::max(0.0f, std::min(870.0f, new_y));

        x = new_x;
        y = new_y;

        is_skill_3_cooling_down = true;
        skill_3_cool_down_end_time = now + 10.0f;
    }

    if (is_skill_3_cooling_down) {
        if (now >= skill_3_cool_down_end_time) {
            is_skill_3_cooling_down = false;
        }
    }
}

void player::skill_4_big_sword()
{
    float now = GetTime();

    if (level >= 7 && IsKeyPressed(KEY_C) && !is_skill_4_cooling_down && !_weapon.getIsSkill4Active()) {
        _weapon.startSkill4();
        is_skill_4_cooling_down = true;
        skill_4_cool_down_end_time = now + 36.0f - (level * 3);
        _soundManager->PlaySkill_3();
    }

    if (_weapon.getIsSkill4Active() == false && is_skill_4_cooling_down) {
    }

    if (is_skill_4_cooling_down) {
        if (now >= skill_4_cool_down_end_time) {
            is_skill_4_cooling_down = false;
        }
    }
}

void player::skill_update()
{
    skill_2_violence();
    skill_3_blink();
    skill_4_big_sword();
}


//-----------------enemy--------------------
enemy::enemy()
{
    type = enemyType(RandInt(0,3));
    _player = nullptr;
    x = RandInt(0,1170);y = RandInt(0,870);
    switch (type)
    {
        case enemyType::chi:blood=50; power=5;speed =1;_bubble = bubble();exp = 1;break;
        case enemyType::mei:blood=30; power=10;speed =1.5;_bubble = bubble(bubbleType::bubble_mei);exp = 2;break;     //远
        case enemyType::wang:blood=100; power=15;speed =0.5;_bubble = bubble();exp = 2;break;
        case enemyType::liang:blood=20; power=10;speed =2;_bubble = bubble(bubbleType::bubble_liang);exp = 2;break;     //远
        default:break;
    }
}

enemy::enemy(const enemyType& _t)
{
    type = _t;
    _player = nullptr;
    x = RandInt(0, 1200);
    y = RandInt(0, 900);
    switch (type)
    {
    case enemyType::boss_level_3:blood=600; power=30;speed =2;_bubble = bubble();exp = 20;break;
    case enemyType::boss_level_5:blood=2000; power=0;speed =2;_bubble = bubble(bubbleType::bubble_boss);exp = 30;break;
    case enemyType::boss_level_8:blood=5000; power=40;speed =3;_bubble = bubble();exp = 10;break;
    case enemyType::boss_level_10:blood=6000; power=30;speed =3.5;_bubble = bubble();exp = 50;break;
    default:break;
    }
}

void enemy::move()
{
    if (_player == nullptr) return;
    
    float dx = _player->getX() - x;
    float dy = _player->getY() - y;
    float distance = std::hypot(dx, dy);

    if (distance <= 0.001f) return;
    float dir_x = dx / distance;
    float dir_y = dy / distance;

    float attack_range = 50.0f;
    float repel_range = 40.0f;
    float backrate = 0.5f;


    switch (type) {
    case enemyType::chi:
    case enemyType::wang:
        attack_range = 20.0f;
        repel_range = 10.0f;
        backrate = 0.3f;
        break;
    case enemyType::mei:
        attack_range = 200.0f;
        repel_range = 190.0f;
        backrate = 0.4f;
        break;
    case enemyType::liang:
        attack_range = 400.0f;
        repel_range = 390.0f;
        backrate = 0.3f;
        break;
    case enemyType::boss_level_3:
    case enemyType::boss_level_8:
        attack_range = 20.0f;
        repel_range = 10.0f;
        backrate = 0.8f;
        break;
    case enemyType::boss_level_5:
        attack_range = 320.0f;
        repel_range = 310.0f;
        backrate = 0.8f;
        break;
    case enemyType::boss_level_10:
        attack_range = 150.0f;
        repel_range = 145.0f;
        backrate = 0.8f;
        break;
    default:
        return;
    }

    float move_x = 0.0f;
    float move_y = 0.0f;
    if (distance > attack_range) {
        move_x = dir_x * speed;
        move_y = dir_y * speed;
    } else if (distance < repel_range) {
        move_x = -dir_x * speed * backrate;;
        move_y = -dir_y * speed * backrate;;
    }

    float new_x = x + move_x;
    float new_y = y + move_y;
    
    // 边界限制
    if (new_x < 0) {
        x = 0;
    } else if (new_x > 1170) {
        x = 1170;
    } else {
        x = new_x;
    }
    
    if (new_y < 0) {
        y = 0;
    } else if (new_y > 870) {
        y = 870;
    } else {
        y = new_y;
    }
}


//-----------------boss----------------------
boss::boss(enemyType t):enemy(t)
{
    explosion_last_time = GetTime();
    is_exploding = false;
    explosion_damage_dealt = false;
    setSound(SoundManager::getInstance());
    //爆炸范围区别
    if (t == enemyType::boss_level_10) {
        explosion_range = 300.0f;
    } else {
        explosion_range = 200.0f;
    }
    bubble_skill_last_time = GetTime();
    level10_bubbles.clear();
}

void boss::teleport()
{
    float now = GetTime();

    if (now - last_teleport_time >= teleport_cooldown )
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_real_distribution<double> angle_dist(0.0, 2 * M_PI);

        double theta = angle_dist(gen);
        double dir_x = std::cos(theta);
        double dir_y = std::sin(theta);

        double d_max = 1e9;

        _soundManager -> PlayTeleport();

        if (dir_x < 0) {
            double d_left = (0 - x) / dir_x;
            d_max = std::min(d_max, d_left);
        } else if (dir_x > 0) {
            double d_right = (1200 - x) / dir_x;
            d_max = std::min(d_max, d_right);
        }

        if (dir_y < 0) {
            double d_down = (0 - y) / dir_y;
            d_max = std::min(d_max, d_down);
        } else if (dir_y > 0) {
            double d_up = (900 - y) / dir_y;
            d_max = std::min(d_max, d_up);
        }

        double actual_dist = std::min(d_max, 200.0);
        double new_x = x + dir_x * actual_dist;
        double new_y = y + dir_y * actual_dist;

        x = (new_x < 0.0) ? 0.0 : ((new_x > 1200.0) ? 1200.0 : new_x);
        y = (new_y < 0.0) ? 0.0 : ((new_y > 900.0) ? 900.0 : new_y);

        last_teleport_time = now;
    }
    else return;
}

void boss::updateExplosionSkill()
{
    if (getType() != enemyType::boss_level_8 && getType() != enemyType::boss_level_10) return;
    
    float now = GetTime();

    if (is_exploding) {
        float elapsed = now - explosion_start_time;
        if (elapsed >= explosion_warning_duration + 0.1f) {
            is_exploding = false;
            explosion_damage_dealt = false;
            explosion_last_time = now;
        }
        return;
    }

    if (now - explosion_last_time >= explosion_cooldown) {
        explosion_start_time = now;
        is_exploding = true;
        explosion_damage_dealt = false;
    }
}

void boss::updateBubbleSkill()
{
    if (getType() != enemyType::boss_level_10 || getPlayer() == nullptr) return;
    
    float now = GetTime();

    level10_bubbles.erase(
        std::remove_if(level10_bubbles.begin(), level10_bubbles.end(),
            [](bubble& b) { return !b.getIsActive() || b.isExpired(); }),
        level10_bubbles.end()
    );

    float player_x = getPlayer()->getX();
    float player_y = getPlayer()->getY();
    for (auto& b : level10_bubbles) {
        if (b.getIsActive() && !b.isExpired()) {
            b.updateTracking(player_x, player_y);
        }
    }

    if (now - bubble_skill_last_time >= bubble_skill_cooldown) {
        float boss_x = getX();
        float boss_y = getY();
        float dx = player_x - boss_x;
        float dy = player_y - boss_y;
        float distance = std::hypot(dx, dy);

        float offset_x = 0.0f;
        float offset_y = 0.0f;
        if (distance > 0.001f) {
            float dir_x = dx / distance;
            float dir_y = dy / distance;
            offset_x = -dir_y;
            offset_y = dir_x;
        } else {
            offset_x = 1.0f;
            offset_y = 0.0f;
        }

        float offset_distance = 30.0f;
        for (int i = 0; i < 2; i++) {
            bubble newBubble(bubbleType::bubble_boss_level10);
            float side_offset = (i == 0) ? -offset_distance : offset_distance;
            float bubble_x = boss_x + offset_x * side_offset;
            float bubble_y = boss_y + offset_y * side_offset;
            newBubble.setPosition(bubble_x, bubble_y);
            newBubble.setSpawnTime(now);
            level10_bubbles.push_back(newBubble);
        }
        bubble_skill_last_time = now;
    }
}

Color boss::getBossColor() const
{
    Color baseColor = PURPLE;

    if ((getType() != enemyType::boss_level_8 && getType() != enemyType::boss_level_10) || !is_exploding) {
        return baseColor;
    }
    
    float now = GetTime();
    float elapsed = now - explosion_start_time;

    if (elapsed < explosion_warning_duration) {
        float ratio = elapsed / explosion_warning_duration;
        unsigned char r = static_cast<unsigned char>(147 + (139 - 147) * ratio);
        unsigned char g = static_cast<unsigned char>(112 + (0 - 112) * ratio);
        unsigned char b = static_cast<unsigned char>(219 + (0 - 219) * ratio);
        return Color{r, g, b, 255};
    }
    
    return Color{139, 0, 0, 255};
}

float boss::getBloodMax() const
{
    switch (getType())
    {
    case enemyType::boss_level_3:
        return 600.0f;
    case enemyType::boss_level_5:
        return 2000.0f;
    case enemyType::boss_level_8:
        return 5000.0f;
    case enemyType::boss_level_10:
        return 6000.0f;
    default:
        return 100.0f;
    }
}

bool boss::canTeleport() const
{
    if (getType() != enemyType::boss_level_5 && getType() != enemyType::boss_level_10) {
        return false;
    }
    float now = GetTime();
    return (now - last_teleport_time >= teleport_cooldown);
}





