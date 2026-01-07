#include "Window.h"


//--------------Window------------------
Window* Window::Window_Singleton = nullptr;
Window* Window::getInstance()
{
    if (Window_Singleton == nullptr) Window_Singleton = new Window();
    return Window_Singleton;
}

Window::Window()
{
    _Font_Singleton = Chinese_Font::getInstance();
    _IndividualManager_Singleton = IndividualManager::getInstance();
    _ParticleSystem = ParticleSystem::getInstance();
    _SoundManager_Singleton = SoundManager::getInstance();
}

    //---startMenu---
void Window::condition_startMenu(Font f)
{
    // 背景
    for (int y = 0; y < 900; y++) {
        float ratio = y / 900.0f;
        Color bgColor = Color{
            static_cast<unsigned char>(50 + ratio * 30),
            static_cast<unsigned char>(50 + ratio * 30),
            static_cast<unsigned char>(70 + ratio * 30),
            255
        };
        DrawLine(0, y, 1200, y, bgColor);
    }

    // 标题
    float titleSize = 80;
    Vector2 titleSizeVec = MeasureTextEx(f, "鬼灭之刃", titleSize, 1);
    Vector2 titlePos = { (1200.0f - titleSizeVec.x) / 2.0f, 200.0f };
    Vector2 titleShadowPos = { titlePos.x + 5, titlePos.y + 5 };

    DrawTextEx(f, "鬼灭之刃", titleShadowPos, titleSize, 1, Color{0, 0, 0, 150});

    DrawTextEx(f, "鬼灭之刃", titlePos, titleSize, 1, Color{255, 200, 50, 255});

    // 副标题
    Vector2 subtitleSize = MeasureTextEx(f, "1 2 1 3", 30, 1);
    Vector2 subtitlePos = { (1200.0f - subtitleSize.x) / 2.0f, 300.0f };
    DrawTextEx(f, "1 2 1 3", subtitlePos, 30, 1, Color{200, 200, 200, 255});

    // 开始游戏按钮
    Rectangle button = { 450, 450, 300, 80 };
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, button);

    Rectangle shadowRect = { button.x + 4, button.y + 4, button.width, button.height };
    DrawRectangleRounded(shadowRect, 0.3f, 8, Color{0, 0, 0, 100});

    Color buttonColor = isHovered ? Color{255, 180, 0, 255} : Color{255, 140, 0, 255};
    DrawRectangleRounded(button, 0.3f, 8, buttonColor);

    DrawRectangleRoundedLinesEx(button, 0.3f, 8, 3.0f, Color{255, 220, 100, 255});

    Vector2 textSize = MeasureTextEx(f, "开始游戏", 45, 1);
    Vector2 textPos = { button.x + (button.width - textSize.x) / 2, button.y + (button.height - textSize.y) / 2 };
    DrawTextEx(f, "开始游戏", textPos, 45, 1, Color{50, 30, 10, 255});

    if (isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        _SoundManager_Singleton->PlayButtonClick();
            _gameCondition = GameCondition::gaming;
    }

    // 规则按钮
    Rectangle ruleButton = { 450, 550, 300, 80 };
    Vector2 ruleMousePos = GetMousePosition();
    bool isRuleHovered = CheckCollisionPointRec(ruleMousePos, ruleButton);

    Rectangle ruleShadowRect = { ruleButton.x + 4, ruleButton.y + 4, ruleButton.width, ruleButton.height };
    DrawRectangleRounded(ruleShadowRect, 0.3f, 8, Color{0, 0, 0, 100});

    Color ruleButtonColor = isRuleHovered ? Color{100, 150, 255, 255} : Color{80, 120, 200, 255};
    DrawRectangleRounded(ruleButton, 0.3f, 8, ruleButtonColor);

    DrawRectangleRoundedLinesEx(ruleButton, 0.3f, 8, 3.0f, Color{150, 180, 255, 255});

    Vector2 ruleTextSize = MeasureTextEx(f, "游戏规则", 45, 1);
    Vector2 ruleTextPos = { ruleButton.x + (ruleButton.width - ruleTextSize.x) / 2, ruleButton.y + (ruleButton.height - ruleTextSize.y) / 2 };
    DrawTextEx(f, "游戏规则", ruleTextPos, 45, 1, WHITE);

    if (isRuleHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        _SoundManager_Singleton->PlayButtonClick();
        ruleCurrentPage = 0;  // 重置到第一页
        _gameCondition = GameCondition::rule;
    }

    // 提示文字
    Vector2 hintSize = MeasureTextEx(f, "使用方向键移动，消灭所有鬼！", 24, 1);
    Vector2 hintPos = { (1200.0f - hintSize.x) / 2.0f, 650.0f };
    DrawTextEx(f, "使用方向键移动，消灭所有鬼！", hintPos, 24, 1, Color{180, 180, 180, 255});
}

    //---rule---
void Window::condition_rule(Font f)
{
    //背景
    for (int y = 0; y < 900; y++) {
        float ratio = y / 900.0f;
        Color bgColor = Color{
            static_cast<unsigned char>(40 + ratio * 20),
            static_cast<unsigned char>(40 + ratio * 20),
            static_cast<unsigned char>(60 + ratio * 20),
            255
        };
        DrawLine(0, y, 1200, y, bgColor);
    }

    Rectangle panel = { 50, 50, 1100, 750 };
    DrawRectangleRounded(panel, 0.1f, 10, Color{30, 30, 40, 240});
    DrawRectangleRoundedLinesEx(panel, 0.1f, 10, 3.0f, Color{100, 100, 120, 255});

    float fontSize = 24.0f;
    float lineHeight = 35.0f;
    float startY = 100.0f;
    float startX = 100.0f;
    float maxWidth = 1000.0f;

    // 页码内容管理
    if (ruleCurrentPage == 0) {
        Vector2 titleSize = MeasureTextEx(f, "-------游戏介绍-------", fontSize + 10, 1);
        Vector2 titlePos = { (1200.0f - titleSize.x) / 2.0f, startY };
        DrawTextEx(f, "-------游戏介绍-------", titlePos, fontSize + 10, 1, Color{255, 200, 50, 255});

        float currentY = startY + 60.0f;
        const char* introLines[] = {
            "主角-我-生在一个有很多-鬼-的世界，",
            "作为被太阳选中的人，要在战斗中一步步变强，",
            "学习招式（之型）",
            "打败代表着最高战力的 上弦鬼 ；叁 , 贰 , 壹",
            "以及最终的鬼王-鬼-"
        };

        for (int i = 0; i < 5; i++) {
            DrawTextEx(f, introLines[i], {startX, currentY}, fontSize, 1, Color{220, 220, 220, 255});
            currentY += lineHeight;
        }
    }
    else if (ruleCurrentPage == 1) {
        Vector2 titleSize = MeasureTextEx(f, "-------技能介绍-------", fontSize + 10, 1);
        Vector2 titlePos = { (1200.0f - titleSize.x) / 2.0f, startY };
        DrawTextEx(f, "-------技能介绍-------", titlePos, fontSize + 10, 1, Color{255, 200, 50, 255});

        float currentY = startY + 60.0f;
        const char* skillLines[] = {
            "呼吸法：3级解锁，每斩杀一个鬼，恢复5点生命值",
            "",
            "一之型.斑纹(Z): 4级解锁,开启后伤害增加1.5倍，持续5秒",
            "",
            "二之型.雷闪(X): 5级解锁,使用后向移动方向瞬移200像素",
            "",
            "三之型.赫刀(C): 7级解锁,使用后挥动 太阳之刃 ，造成大量范围伤害"
        };

        for (int i = 0; i < 7; i++) {
            Color textColor = (i == 0 || i == 2 || i == 4 || i == 6) ? Color{220, 220, 220, 255} : Color{150, 150, 150, 255};
            DrawTextEx(f, skillLines[i], {startX, currentY}, fontSize, 1, textColor);
            currentY += lineHeight;
        }
    }
    else if (ruleCurrentPage == 2) {
        Vector2 titleSize = MeasureTextEx(f, "-------敌人介绍-------", fontSize + 10, 1);
        Vector2 titlePos = { (1200.0f - titleSize.x) / 2.0f, startY };
        DrawTextEx(f, "-------敌人介绍-------", titlePos, fontSize + 10, 1, Color{255, 200, 50, 255});

        float currentY = startY + 60.0f;
        const char* enemyLines[] = {
            "-enemy-",
            "魑：近战刺客鬼",
            "魅：远程法术鬼",
            "魍：近战战士鬼",
            "魉：远程箭术鬼",
            "",
            "-boss-",
            "上弦-叁： 近战超强鬼 ",
            "上弦-贰： 远程超强鬼   技能：闪避",
            "上弦-壹： 近战爆炸鬼   技能：爆炸",
            "鬼王-鬼： 超强的鬼王   技能：闪避，爆炸，追踪法球"
        };

        for (int i = 0; i < 11; i++) {
            Color textColor = Color{220, 220, 220, 255};
            if (i == 0 || i == 6) {
                textColor = Color{255, 200, 50, 255};
            } else if (i == 1 || i == 2 || i == 3 || i == 4) {
                // enemy颜色
                if (i == 1) textColor = RED;
                else if (i == 2) textColor = YELLOW;
                else if (i == 3) textColor = BLUE;
                else if (i == 4) textColor = GREEN;
            } else if (i >= 7) {
                textColor = PURPLE;
            }
            DrawTextEx(f, enemyLines[i], {startX, currentY}, fontSize, 1, textColor);
            currentY += lineHeight;
        }
    }

    // 上一页按钮
    if (ruleCurrentPage > 0) {
        Rectangle prevButton = { 100, 750, 150, 50 };
        Vector2 mousePos = GetMousePosition();
        bool isPrevHovered = CheckCollisionPointRec(mousePos, prevButton);

        Color prevButtonColor = isPrevHovered ? Color{150, 150, 200, 255} : Color{100, 100, 150, 255};
        DrawRectangleRounded(prevButton, 0.2f, 5, prevButtonColor);
        DrawRectangleRoundedLinesEx(prevButton, 0.2f, 5, 2.0f, Color{200, 200, 255, 255});

        Vector2 prevTextSize = MeasureTextEx(f, "上一页", 22, 1);
        Vector2 prevTextPos = { prevButton.x + (prevButton.width - prevTextSize.x) / 2, prevButton.y + (prevButton.height - prevTextSize.y) / 2 };
        DrawTextEx(f, "上一页", prevTextPos, 22, 1, WHITE);

        if (isPrevHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            _SoundManager_Singleton->PlayButtonClick();
            ruleCurrentPage--;
        }
    }

    // 下一页按钮
    if (ruleCurrentPage < ruleTotalPages - 1) {
        Rectangle nextButton = { 950, 750, 150, 50 };
        Vector2 mousePos = GetMousePosition();
        bool isNextHovered = CheckCollisionPointRec(mousePos, nextButton);

        Color nextButtonColor = isNextHovered ? Color{150, 150, 200, 255} : Color{100, 100, 150, 255};
        DrawRectangleRounded(nextButton, 0.2f, 5, nextButtonColor);
        DrawRectangleRoundedLinesEx(nextButton, 0.2f, 5, 2.0f, Color{200, 200, 255, 255});

        Vector2 nextTextSize = MeasureTextEx(f, "下一页", 22, 1);
        Vector2 nextTextPos = { nextButton.x + (nextButton.width - nextTextSize.x) / 2, nextButton.y + (nextButton.height - nextTextSize.y) / 2 };
        DrawTextEx(f, "下一页", nextTextPos, 22, 1, WHITE);

        if (isNextHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            _SoundManager_Singleton->PlayButtonClick();
            ruleCurrentPage++;
        }
    }

    // 页码指示
    char pageText[32];
    snprintf(pageText, sizeof(pageText), "第 %d / %d 页", ruleCurrentPage + 1, ruleTotalPages);
    Vector2 pageTextSize = MeasureTextEx(f, pageText, 20, 1);
    Vector2 pageTextPos = { (1200.0f - pageTextSize.x) / 2.0f, 760.0f };
    DrawTextEx(f, pageText, pageTextPos, 20, 1, Color{180, 180, 180, 255});

    // 绘制返回按钮
    Rectangle backButton = { 500, 750, 200, 50 };
    Vector2 mousePos = GetMousePosition();
    bool isBackHovered = CheckCollisionPointRec(mousePos, backButton);

    Color backButtonColor = isBackHovered ? Color{200, 100, 100, 255} : Color{150, 70, 70, 255};
    DrawRectangleRounded(backButton, 0.2f, 5, backButtonColor);
    DrawRectangleRoundedLinesEx(backButton, 0.2f, 5, 2.0f, Color{255, 150, 150, 255});

    Vector2 backTextSize = MeasureTextEx(f, "返回主菜单", 22, 1);
    Vector2 backTextPos = { backButton.x + (backButton.width - backTextSize.x) / 2, backButton.y + (backButton.height - backTextSize.y) / 2 };
    DrawTextEx(f, "返回主菜单", backTextPos, 22, 1, WHITE);

    if (isBackHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        _SoundManager_Singleton->PlayButtonClick();
        _gameCondition = GameCondition::startMenu;
    }
}



    //---gaming---
// 血条的辅助函数
void Window::drawHealthBar(float x, float y, float width, float height, float current, float max, Color color, Color bgColor)
{
    // 背景
    Rectangle bgRect = {x, y, width, height};
    DrawRectangleRounded(bgRect, 0.3f, 8, bgColor);

    // 血量
    float ratio = (max > 0.0f) ? (current / max) : 0.0f;
    ratio = (ratio < 0.0f) ? 0.0f : ((ratio > 1.0f) ? 1.0f : ratio);

    float currentWidth = width * ratio;
    if (currentWidth > 0.0f) {
        Rectangle currentRect = {x, y, currentWidth, height};
        DrawRectangleRounded(currentRect, 0.3f, 8, color);
    }

    // 边框
    DrawRectangleRoundedLinesEx(bgRect, 0.3f, 8, 2.0f, BLACK);
}

// 经验条辅助函数
void Window::drawExperienceBar(float x, float y, float width, float height, float current, float max, Color color, Color bgColor)
{
    // 背景
    Rectangle bgRect = {x, y, width, height};
    DrawRectangleRounded(bgRect, 0.3f, 8, bgColor);

    // 经验
    float ratio = (max > 0.0f) ? (current / max) : 0.0f;
    ratio = (ratio < 0.0f) ? 0.0f : ((ratio > 1.0f) ? 1.0f : ratio);

    float currentWidth = width * ratio;
    if (currentWidth > 0.0f) {
        Rectangle currentRect = {x, y, currentWidth, height};
        DrawRectangleRounded(currentRect, 0.3f, 8, color);
    }

    // 边框
    DrawRectangleRoundedLinesEx(bgRect, 0.3f, 8, 2.0f, BLACK);
}

void Window::draw_player_info(Font f)
{
    float now = GetTime();
    DrawFPS(10,10);  //帧率显示
    player& p = _IndividualManager_Singleton->getPlayer();

    // 血条
    DrawTextEx(f, "生命值:", {10, 70}, 18, 1, BLACK);
    drawHealthBar(85, 72, 200, 20, p.getBlood(), p.getBloodMax(), RED, Color{0, 50, 50, 255});

    // 等级
    DrawTextEx(f,TextFormat("等级:%d/10",static_cast<int>(p.getLevel())),{10,40} ,20,1,BLACK);

    // 经验条
    DrawTextEx(f, "经验值:", {10, 100}, 18, 1, BLACK);
    drawExperienceBar(85, 102, 200, 20, static_cast<float>(p.getExperience()), static_cast<float>(p.getExperienceMax()), YELLOW, Color{0, 50, 50, 255});

    if (p.getLevel() >=3 ) DrawTextEx(f,TextFormat("呼吸法.被动"),{1000,40} ,20,1,BLACK);
    if (p.getLevel() >=4 ) DrawTextEx(f,TextFormat("一之型.斑纹(Z)"),{1000,60} ,20,1,BLACK);
    if (p.getLevel() >=4 && (now <= p.getSkill_2EndTime())) DrawTextEx(f,TextFormat("%.1f",p.getSkill_2EndTime()-now),{1150,60} ,20,1,BLACK);
    if (p.getLevel() >=5 ) DrawTextEx(f,TextFormat("二之型.雷闪(X)"),{1000,80} ,20,1,BLACK);
    if (p.getLevel() >=5 && (now <= p.getSkill_3EndTime())) DrawTextEx(f,TextFormat("%.1f",p.getSkill_3EndTime()-now),{1150,80} ,20,1,BLACK);
    if (p.getLevel() >=7 ) DrawTextEx(f,TextFormat("三之型.赫刀(C)"),{1000,100} ,20,1,BLACK);
    if (p.getLevel() >=7 && (now <= p.getSkill_4EndTime())) DrawTextEx(f,TextFormat("%.1f",p.getSkill_4EndTime()-now),{1150,100} ,20,1,BLACK);
}

void Window::draw_player(Font f)
{
    player& p = _IndividualManager_Singleton->getPlayer();
    float fontsize = p.getFontSize();

    if (p.getIsAttacked() == true)
    {
        fontsize = fontsize * 4 / 3;
        p.setIsAttacked(false);
    }

    p.update();
    p.skill_update();
    Vector2 pos = {p.getX(), p.getY()};
    DrawTextEx(f,TextFormat("我"),{pos},fontsize,1,BLACK);

}

void Window::draw_weapon(Font f)
{
    player& p = _IndividualManager_Singleton->getPlayer();

    p.getWeapon().update();
    float orbit_angle = p.getWeapon().getAngle();

    if (p.getWeapon().getIsSkill4Active()) {
        float base_dist = 40.0f;
        float char_spacing = 25.0f;
        const char* big_sword_chars[6] = {"大", "刀", "斩", "击", "破", "灭"};
        int char_count = 6;
        float fontsize = 40.0f;

        Color color = RED;

        for (int i = 0; i < char_count; i++)
        {
            float dist = base_dist + i * char_spacing + 15.0f;
            Vector2 char_pos = {
                p.getX() + cosf(orbit_angle) * dist + 15.0f,
                p.getY() + sinf(orbit_angle) * dist + 15.0f
            };
            float w_angle = orbit_angle * 180.0f / PI;
            Vector2 w_size = MeasureTextEx(f, big_sword_chars[i], fontsize, 1);
            Vector2 w_origin = { w_size.x / 2, w_size.y / 2 };

            DrawTextPro(f, big_sword_chars[i], char_pos, w_origin, w_angle - 90.0f, fontsize, 1, color);
        }
        return;
    }

    float base_dist = 40.0f;
    float char_spacing = 25.0f;

    const char* weapon_chars[4];
    int char_count = 0;

    if (p.getLevel() >= 8) {
        weapon_chars[0] = "鬼"; weapon_chars[1] = "灭"; weapon_chars[2] = "之"; weapon_chars[3] = "刃";
        char_count = 4;
    } else if (p.getLevel() >= 6) {
        weapon_chars[0] = "日"; weapon_chars[1] = "轮"; weapon_chars[2] = "刀";
        char_count = 3;
    } else if (p.getLevel() >= 4) {
        weapon_chars[0] = "大"; weapon_chars[1] = "刀";
        char_count = 2;
    } else {
        weapon_chars[0] = "刀";
        char_count = 1;
    }

    Color color= BLACK;
    if (p.getIsSkill_2Active() == true) { color = RED;}

    for (int i = 0; i < char_count; i++)
    {
        float dist = base_dist + i * char_spacing + 15.0f;  // 15.0f 是为了让字心在轨道上
        Vector2 char_pos = {
            p.getX() + cosf(orbit_angle) * dist + 15.0f,
            p.getY() + sinf(orbit_angle) * dist + 15.0f
        };
        float w_angle = orbit_angle * 180.0f / PI;
        Vector2 w_size = MeasureTextEx(f, weapon_chars[i], 30, 1);
        Vector2 w_origin = { w_size.x / 2, w_size.y / 2 };

        DrawTextPro(f, weapon_chars[i], char_pos, w_origin, w_angle - 90.0f, 30, 1, color);
    }
}

void Window::draw_enemies(Font f)
{
    _IndividualManager_Singleton -> refreshEnemy();
    for (auto it = _IndividualManager_Singleton->getEnemies().begin();it != _IndividualManager_Singleton->getEnemies().end(); it++)
    {
        float fontsize = 30;
        if (it->getIsAttacked() == true)
        {
            fontsize = 40;
            it->setIsAttacked(false);
        }

        it->update();
        Vector2 pos = {it->getX(),it->getY()};
        switch (it->getType())
        {
        case enemyType::chi:DrawTextEx(f,"魑",pos,fontsize,1,RED);break;
        case enemyType::mei:DrawTextEx(f,"魅",pos,fontsize,1,YELLOW);break;
        case enemyType::wang:DrawTextEx(f,"魍",pos,fontsize,1,BLUE);break;
        case enemyType::liang:DrawTextEx(f,"魉",pos,fontsize,1,GREEN);break;
        default:break;
        }
    }
}

void Window::draw_bubble()
{
    for (auto it = _IndividualManager_Singleton->getEnemies().begin();it != _IndividualManager_Singleton->getEnemies().end(); ++it)
    {
        if ((it->getBubble().getType() == bubbleType::bubble_mei || it->getBubble().getType() == bubbleType::bubble_liang)
            && it->getPlayer() != nullptr)
        {
            bool justShot = it->getBubble().update(it->getX(),it->getY(),it->getPlayer()->getX(),it->getPlayer()->getY());
            if (justShot) {
                _SoundManager_Singleton->PlayBubbleShot();
            }
            DrawCircleV({it->getBubble().getX(),it->getBubble().getY()}, 5 , it->getBubble().getColor());
        }
    }

    if (_IndividualManager_Singleton->getIsBoss() == true)
    {
        boss& _boss = _IndividualManager_Singleton->getBoss();
        if (_boss.getBubble().getType() == bubbleType::bubble_boss && _boss.getPlayer() != nullptr)
        {
            bool justShot = _boss.getBubble().update(_boss.getX(), _boss.getY(), _boss.getPlayer()->getX(), _boss.getPlayer()->getY());
            if (justShot) {
                _SoundManager_Singleton->PlayBubbleShot();
            }
            DrawCircleV({_boss.getBubble().getX(), _boss.getBubble().getY()}, 8, _boss.getBubble().getColor());
        }

        if (_boss.getType() == enemyType::boss_level_10) {
            for (const auto& b : _boss.getLevel10Bubbles()) {
                if (b.getIsActive() && !b.isExpired()) {
                    DrawCircleV({b.getX(), b.getY()}, 6, b.getColor());
                }
            }
        }
    }
}

void Window::draw_boss(Font f)
{
    _IndividualManager_Singleton -> refreshBoss();
    if (_IndividualManager_Singleton->getIsBoss() == true)
    {
        boss& _boss = _IndividualManager_Singleton -> getBoss();
        float fontsize = 50;
        if (_boss.getIsAttacked() == true)
        {
            fontsize = 60;
            _boss.setIsAttacked(false);
        }

        _boss.update();
        Vector2 pos = {_boss.getX(),_boss.getY()};
        Color bossColor = _boss.getBossColor();

        // 字符绘制位置是左上角，需要偏移到中心
        const char* bossChar = "壹";
        if (_boss.getType() == enemyType::boss_level_10) {
            bossChar = "鬼";
        } else if (_boss.getType() == enemyType::boss_level_8) {
            bossChar = "壹";
        } else if (_boss.getType() == enemyType::boss_level_5) {
            bossChar = "贰";
        } else if (_boss.getType() == enemyType::boss_level_3) {
            bossChar = "叁";
        }
        Vector2 textSize = MeasureTextEx(f, bossChar, fontsize, 1);
        Vector2 centerPos = {pos.x + textSize.x / 2.0f, pos.y + textSize.y / 2.0f};

        // 爆炸范围特效
        if ((_boss.getType() == enemyType::boss_level_8 || _boss.getType() == enemyType::boss_level_10) && _boss.isExploding()) {
            float now = GetTime();
            float elapsed = now - _boss.getExplosionStartTime();
            float warning_duration = _boss.getExplosionWarningDuration();
            float explosion_range = _boss.getExplosionRange();

            if (elapsed < warning_duration) {
                float ratio = elapsed / warning_duration;  // 0.0到1.0
                unsigned char alpha = static_cast<unsigned char>(40 + ratio * 80);
                unsigned char r = static_cast<unsigned char>(255);
                unsigned char g = static_cast<unsigned char>(165 - ratio * 165);
                unsigned char b = static_cast<unsigned char>(0);
                Color circleColor = Color{r, g, b, alpha};

                DrawCircleV(centerPos, explosion_range, circleColor);
                Color innerColor = Color{r, g, b, static_cast<unsigned char>(alpha * 0.6f)};
                DrawCircleV(centerPos, explosion_range * 0.7f, innerColor);
                DrawCircleLinesV(centerPos, explosion_range, Color{r, g, b, static_cast<unsigned char>(alpha + 60)});
            }
            else if (elapsed < warning_duration + 0.1f) {
                Color explosionColor = Color{255, 0, 0, 180};
                DrawCircleV(centerPos, explosion_range, explosionColor);
                DrawCircleLinesV(centerPos, explosion_range, Color{255, 255, 0, 255});
                DrawCircleLinesV(centerPos, explosion_range * 1.15f, Color{255, 100, 0, 200});
                DrawCircleLinesV(centerPos, explosion_range * 1.3f, Color{255, 50, 0, 150});
            }
        }

        switch (_boss.getType())
        {
        case enemyType::boss_level_3:DrawTextEx(f,"叁",pos,fontsize,1,PURPLE);break;
        case enemyType::boss_level_5:DrawTextEx(f,"贰",pos,fontsize,1,PURPLE);break;
        case enemyType::boss_level_8:DrawTextEx(f,"壹",pos,fontsize,1,bossColor);break;
        case enemyType::boss_level_10:DrawTextEx(f,"鬼",pos,fontsize,1,bossColor);break;
        default:break;
        }
    }
}

void Window::draw_boss_blood(Font f)
{
    if (_IndividualManager_Singleton->getIsBoss() == true)
    {
        boss& _boss = _IndividualManager_Singleton -> getBoss();

        // Boss血条
        DrawTextEx(f, "Boss生命值:", {400, 20}, 18, 1, BLACK);
        float bossMaxBlood = _boss.getBloodMax();
        drawHealthBar(520, 22, 400, 25, _boss.getBlood(), bossMaxBlood, Color{200, 0, 200, 255}, Color{0, 50, 50, 255});
    }

}


void Window::condition_gaming(Font f)
{
    // 暂停按钮
    Rectangle pauseButton = { 1090, 840, 100, 45 };
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, pauseButton);

    // 按钮阴影
    Rectangle shadowRect = { pauseButton.x + 2, pauseButton.y + 2, pauseButton.width, pauseButton.height };
    DrawRectangleRounded(shadowRect, 0.2f, 5, Color{0, 0, 0, 100});

    // 按钮主体
    Color buttonColor = isHovered ? Color{220, 180, 0, 255} : Color{200, 150, 0, 255};
    DrawRectangleRounded(pauseButton, 0.2f, 5, buttonColor);

    // 按钮边框
    DrawRectangleRoundedLinesEx(pauseButton, 0.2f, 5, 2.0f, Color{255, 230, 150, 255});

    // 按钮文字
    Vector2 textSize = MeasureTextEx(f, "暂停", 22, 1);
    Vector2 textPos = { pauseButton.x + (pauseButton.width - textSize.x) / 2, pauseButton.y + (pauseButton.height - textSize.y) / 2 };
    DrawTextEx(f, "暂停", textPos, 22, 1, Color{80, 50, 0, 255});

    if (isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        _SoundManager_Singleton->PlayButtonClick();
        _gameCondition = GameCondition::pause;
    }

    // 更新粒子特效
    update_particle_effects();

    // 绘制
    draw_player_info(f);
    draw_player(f);
    draw_weapon(f);
    draw_enemies(f);
    draw_boss(f);
    draw_bubble();
    draw_boss_blood(f);
    draw_particles();

    _IndividualManager_Singleton -> update();

    // 检查玩家是否死亡
    if (_IndividualManager_Singleton->getPlayer().isDie()) {
        _gameCondition = GameCondition::lose;
        return;
    }

    // 检查boss10是否被打败
    if (_IndividualManager_Singleton->getIsWin()) {
        _gameCondition = GameCondition::success;
        return;
    }
}

    //---pause---
void Window::condition_pause(Font f)
{
    // 暂停界面背景
    DrawRectangle(0, 0, 1200, 900, Color{0, 0, 0, 180});
    Rectangle panel = { 350, 250, 500, 400 };
    DrawRectangleRounded(panel, 0.2f, 10, Color{40, 40, 50, 240});
    DrawRectangleRoundedLinesEx(panel, 0.2f, 10, 3.0f, Color{100, 100, 120, 255});

    // 暂停
    float pauseTextSize = 65;
    Vector2 pauseTextSizeVec = MeasureTextEx(f, "游戏暂停", pauseTextSize, 1);
    Vector2 pauseTextPos = { panel.x + (panel.width - pauseTextSizeVec.x) / 2.0f, 320.0f };
    Vector2 pauseShadowPos = { pauseTextPos.x + 3, pauseTextPos.y + 3 };

    // 文字阴影
    DrawTextEx(f, "游戏暂停", pauseShadowPos, pauseTextSize, 1, Color{0, 0, 0, 200});
    // 主文字
    DrawTextEx(f, "游戏暂停", pauseTextPos, pauseTextSize, 1, Color{255, 255, 255, 255});

    // 返回游戏按钮
    Rectangle resumeButton = { 450, 450, 300, 70 };
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, resumeButton);

    // 按钮阴影
    Rectangle shadowRect = { resumeButton.x + 3, resumeButton.y + 3, resumeButton.width, resumeButton.height };
    DrawRectangleRounded(shadowRect, 0.25f, 8, Color{0, 0, 0, 150});

    // 按钮主体
    Color buttonColor = isHovered ? Color{100, 200, 100, 255} : Color{80, 160, 80, 255};
    DrawRectangleRounded(resumeButton, 0.25f, 8, buttonColor);

    // 按钮边框
    DrawRectangleRoundedLinesEx(resumeButton, 0.25f, 8, 2.0f, Color{150, 255, 150, 255});

    // 按钮文字
    Vector2 textSize = MeasureTextEx(f, "返回游戏", 40, 1);
    Vector2 textPos = { resumeButton.x + (resumeButton.width - textSize.x) / 2, resumeButton.y + (resumeButton.height - textSize.y) / 2 };
    DrawTextEx(f, "返回游戏", textPos, 40, 1, WHITE);

    if (isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        _SoundManager_Singleton->PlayButtonClick();
        _gameCondition = GameCondition::gaming;
    }
}

    //---success---
void Window::condition_success(Font f)
{
    // 成功音效
    if (isplay == false)
    {
        _SoundManager_Singleton->PlayGameSuccess();
        isplay = true;
    }

    // 渐变胜利背景
    for (int y = 0; y < 900; y++) {
        float ratio = y / 900.0f;
        Color bgColor = Color{
            static_cast<unsigned char>(50 + ratio * 100),
            static_cast<unsigned char>(150 + ratio * 50),
            static_cast<unsigned char>(50 + ratio * 100),
            255
        };
        DrawLine(0, y, 1200, y, bgColor);
    }

    // 半透明遮罩
    DrawRectangle(0, 0, 1200, 900, Color{0, 0, 0, 100});

    // 胜利面板
    Rectangle panel = { 300, 200, 600, 500 };
    DrawRectangleRounded(panel, 0.15f, 12, Color{30, 100, 30, 230});
    DrawRectangleRoundedLinesEx(panel, 0.15f, 12, 4.0f, Color{100, 255, 100, 255});

    // 星星光效
    float time = GetTime();
    for (int i = 0; i < 8; i++) {
        float angle = time * 0.5f + i * (2.0f * PI / 8.0f);
        float radius = 150.0f;
        Vector2 starPos = { 600.0f + cosf(angle) * radius, 450.0f + sinf(angle) * radius };
        float alpha = 100 + sinf(time * 2.0f + i) * 50;
        DrawCircleV(starPos, 8, Color{255, 255, 100, static_cast<unsigned char>(alpha)});
    }

    // 通关文字
    float successTextSize = 75;
    Vector2 successTextSizeVec = MeasureTextEx(f, "恭喜通关！", successTextSize, 1);
    Vector2 successTextPos = { panel.x + (panel.width - successTextSizeVec.x) / 2.0f, 280.0f };
    Vector2 successShadowPos = { successTextPos.x + 4, successTextPos.y + 4 };

    // 文字阴影
    DrawTextEx(f, "恭喜通关！", successShadowPos, successTextSize, 1, Color{0, 0, 0, 200});
    // 主文字
    DrawTextEx(f, "恭喜通关！", successTextPos, successTextSize, 1, Color{255, 215, 0, 255});

    // 祝贺文字
    Vector2 congratsSize = MeasureTextEx(f, "你击败了所有鬼！", 30, 1);
    Vector2 congratsPos = { panel.x + (panel.width - congratsSize.x) / 2.0f, 380.0f };
    DrawTextEx(f, "你击败了所有鬼！", congratsPos, 30, 1, Color{255, 255, 200, 255});

    // 重新开始按钮
    Rectangle restartButton = { 450, 500, 300, 70 };
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, restartButton);

    // 按钮阴影
    Rectangle shadowRect = { restartButton.x + 4, restartButton.y + 4, restartButton.width, restartButton.height };
    DrawRectangleRounded(shadowRect, 0.3f, 8, Color{0, 0, 0, 150});

    // 按钮主体
    Color buttonColor = isHovered ? Color{255, 200, 0, 255} : Color{255, 165, 0, 255};
    DrawRectangleRounded(restartButton, 0.3f, 8, buttonColor);

    // 按钮边框
    DrawRectangleRoundedLinesEx(restartButton, 0.3f, 8, 3.0f, Color{255, 255, 150, 255});

    // 按钮文字
    Vector2 textSize = MeasureTextEx(f, "重新开始", 40, 1);
    Vector2 textPos = { restartButton.x + (restartButton.width - textSize.x) / 2, restartButton.y + (restartButton.height - textSize.y) / 2 };
    DrawTextEx(f, "重新开始", textPos, 40, 1, Color{100, 50, 0, 255});

    if (isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        _SoundManager_Singleton->PlayButtonClick();
        resetGame();
        _gameCondition = GameCondition::startMenu;
    }
}

    //---lose---
void Window::condition_lose(Font f)
{
    // 失败音效
    if (isplay == false) {
        _SoundManager_Singleton->PlayGameLose();
        isplay = true;
    }

    // 失败背景
    for (int y = 0; y < 900; y++) {
        float ratio = y / 900.0f;
        Color bgColor = Color{
            static_cast<unsigned char>(80 + ratio * 40),
            static_cast<unsigned char>(20 + ratio * 20),
            static_cast<unsigned char>(20 + ratio * 20),
            255
        };
        DrawLine(0, y, 1200, y, bgColor);
    }


    DrawRectangle(0, 0, 1200, 900, Color{0, 0, 0, 150});

    // 绘制失败面板
    Rectangle panel = { 300, 200, 600, 500 };
    DrawRectangleRounded(panel, 0.15f, 12, Color{60, 20, 20, 230});
    DrawRectangleRoundedLinesEx(panel, 0.15f, 12, 4.0f, Color{200, 80, 80, 255});

    // 绘制"游戏失败"文字
    float failTextSize = 75;
    Vector2 failTextSizeVec = MeasureTextEx(f, "游戏失败", failTextSize, 1);
    Vector2 failTextPos = { panel.x + (panel.width - failTextSizeVec.x) / 2.0f, 280.0f };
    Vector2 failShadowPos = { failTextPos.x + 4, failTextPos.y + 4 };

    // 文字阴影
    DrawTextEx(f, "游戏失败", failShadowPos, failTextSize, 1, Color{0, 0, 0, 200});
    // 主文字
    DrawTextEx(f, "游戏失败", failTextPos, failTextSize, 1, Color{255, 60, 60, 255});

    // 绘制文字
    Vector2 encourageSize = MeasureTextEx(f, "不要放弃，再试一次！", 30, 1);
    Vector2 encouragePos = { panel.x + (panel.width - encourageSize.x) / 2.0f, 380.0f };
    DrawTextEx(f, "不要放弃，再试一次！", encouragePos, 30, 1, Color{255, 200, 200, 255});

    // 绘制重新开始按钮
    Rectangle restartButton = { 450, 500, 300, 70 };
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, restartButton);

    // 按钮阴影
    Rectangle shadowRect = { restartButton.x + 4, restartButton.y + 4, restartButton.width, restartButton.height };
    DrawRectangleRounded(shadowRect, 0.3f, 8, Color{0, 0, 0, 150});

    // 按钮主体
    Color buttonColor = isHovered ? Color{255, 140, 0, 255} : Color{220, 100, 0, 255};
    DrawRectangleRounded(restartButton, 0.3f, 8, buttonColor);

    // 按钮边框
    DrawRectangleRoundedLinesEx(restartButton, 0.3f, 8, 3.0f, Color{255, 200, 150, 255});

    // 按钮文字
    Vector2 textSize = MeasureTextEx(f, "重新开始", 40, 1);
    Vector2 textPos = { restartButton.x + (restartButton.width - textSize.x) / 2, restartButton.y + (restartButton.height - textSize.y) / 2 };
    DrawTextEx(f, "重新开始", textPos, 40, 1, WHITE);

    // 点击检测
    if (isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        _SoundManager_Singleton->PlayButtonClick();
        resetGame();
        _gameCondition = GameCondition::startMenu;
    }
}

//---reset---
void Window::resetGame()
{
    // 重新初始化游戏实体
    _IndividualManager_Singleton->resetGame();
    _ParticleSystem->clear();
    lastPlayerIsAttacked = false;
    lastPlayerIsDead = false;
    isplay = false;
}

//---update---
void Window::Window_update()
{
    InitWindow(1200, 900, "游戏");
    SetTargetFPS(60);

    // 初始化音频设备（在窗口创建后）
    _SoundManager_Singleton->Initialize();

    //字体加载----必须在渲染循环中加载字体----
    _Font_Singleton -> Font_update();
    Font font = _Font_Singleton->getFont();

    while (!WindowShouldClose()) {
        //----------设置---------
        BeginDrawing();
        ClearBackground(GRAY);
        //---------每一帧开始绘制-------------

        switch (_gameCondition)
        {
        case GameCondition::startMenu: condition_startMenu(font); break;
        case GameCondition::gaming: condition_gaming(font); break;
        case GameCondition::pause: condition_pause(font); break;
        case GameCondition::lose: condition_lose(font); break;
        case GameCondition::success: condition_success(font); break;
        case GameCondition::rule: condition_rule(font); break;
        default: break;
        }

        //---------每一帧停止绘制--------------
        EndDrawing();
    }
    CloseWindow();
}

//---particle特效相关函数---
void Window::update_particle_effects()
{
    _ParticleSystem->update();

    player& p = _IndividualManager_Singleton->getPlayer();
    float now = GetTime();

    // Player受伤特效
    if (p.getIsAttacked() && !lastPlayerIsAttacked) {
        Vector2 pos = {p.getX() + 15.0f, p.getY() + 15.0f};
        _ParticleSystem->emit(pos, 8, RED, 150.0f, 0.5f, 3.0f);
        lastPlayerIsAttacked = true;
    } else if (!p.getIsAttacked()) {
        lastPlayerIsAttacked = false;
    }

    // Player死亡特效
    if (p.isDie() && !lastPlayerIsDead) {
        Vector2 pos = {p.getX() + 15.0f, p.getY() + 15.0f};
        _ParticleSystem->emitExplosion(pos, 80, RED, 400.0f, 1.5f);
        for (int i = 0; i < 3; i++) {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
            std::uniform_real_distribution<float> radiusDist(0.0f, 30.0f);
            float angle = angleDist(gen);
            float r = radiusDist(gen);
            Vector2 explodePos = {pos.x + cosf(angle) * r, pos.y + sinf(angle) * r};
            _ParticleSystem->emitExplosion(explodePos, 20, Color{255, 100, 0, 255}, 350.0f, 1.2f);
        }
        lastPlayerIsDead = true;
    } else if (!p.isDie()) {
        lastPlayerIsDead = false;
    }

    // 技能2特效
    static bool lastSkill2Active = false;
    if (p.getIsSkill_2Active() && !lastSkill2Active) {
        lastSkill2Active = true;
    } else if (!p.getIsSkill_2Active()) {
        lastSkill2Active = false;
    }
    if (p.getIsSkill_2Active() && now - lastSkill2Time > 0.1f) {
        Vector2 pos = {p.getX() + 15.0f, p.getY() + 15.0f};
        _ParticleSystem->emitSkill(pos, RED, 40.0f);
        lastSkill2Time = now;
    }

    // 技能3特效
    if (p.getLevel() >= 5 && IsKeyPressed(KEY_X)) {
        Vector2 pos = {p.getX() + 15.0f, p.getY() + 15.0f};
        _ParticleSystem->emitExplosion(pos, 30, YELLOW, 250.0f, 0.4f);
    }

    // 技能4特效
    static bool lastSkill4Active = false;
    if (p.getWeapon().getIsSkill4Active() && !lastSkill4Active) {
        lastSkill4Active = true;
    } else if (!p.getWeapon().getIsSkill4Active()) {
        lastSkill4Active = false;
    }
    if (p.getWeapon().getIsSkill4Active() && now - lastSkill4Time > 0.15f) {
        Vector2 weaponPos = {p.getWeapon().getX(), p.getWeapon().getY()};
        _ParticleSystem->emitSkill(weaponPos, PURPLE, 60.0f);
        lastSkill4Time = now;
    }

    for (auto& enemy : _IndividualManager_Singleton->getEnemies()) {
        Vector2 enemyPos = {enemy.getX() + 15.0f, enemy.getY() + 15.0f};
        if (enemy.getIsAttacked()) {
            Color enemyColor = ORANGE;
            switch(enemy.getType()) {
                case enemyType::chi: enemyColor = RED; break;
                case enemyType::mei: enemyColor = YELLOW; break;
                case enemyType::wang: enemyColor = BLUE; break;
                case enemyType::liang: enemyColor = GREEN; break;
                default: break;
            }
            _ParticleSystem->emit(enemyPos, 5, enemyColor, 120.0f, 0.4f, 2.5f);
        }
    }

    if (_IndividualManager_Singleton->getIsBoss()) {
        boss& _boss = _IndividualManager_Singleton->getBoss();
        float bossCenterX = _boss.getX() + 25.0f;
        float bossCenterY = _boss.getY() + 25.0f;
        Vector2 bossPos = {bossCenterX, bossCenterY};

        if (_boss.getIsAttacked()) {
            _ParticleSystem->emit(bossPos, 15, PURPLE, 180.0f, 0.6f, 4.0f);
        }

        if (_boss.isExploding()) {
            float elapsed = now - _boss.getExplosionStartTime();
            float warning_duration = _boss.getExplosionWarningDuration();
            float explosion_range = _boss.getExplosionRange();

            if (elapsed < warning_duration) {
                float ratio = elapsed / warning_duration;
                int particleCount = static_cast<int>(5 + ratio * 10); // 粒子数量逐渐增加
                Color warningColor = Color{255, static_cast<unsigned char>(165 - ratio * 100), 0, 255};
                _ParticleSystem->emit(bossPos, particleCount, warningColor, 100.0f + ratio * 50.0f, 0.3f, 3.0f + ratio * 2.0f);
            }

            else if (elapsed < warning_duration + 0.1f) {
                static float lastBossExplosionStartTime = -1.0f;
                if (lastBossExplosionStartTime != _boss.getExplosionStartTime()) {
                    _SoundManager_Singleton->PlayExplosion();
                    lastBossExplosionStartTime = _boss.getExplosionStartTime();
                }
                _ParticleSystem->emitExplosion(bossPos, 80, RED, 400.0f, 0.8f);

                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
                std::uniform_real_distribution<float> radiusDist(0.0f, explosion_range);
                for (int i = 0; i < 30; i++) {
                    float angle = angleDist(gen);
                    float r = radiusDist(gen);
                    Vector2 explodePos = {bossCenterX + cosf(angle) * r, bossCenterY + sinf(angle) * r};
                    _ParticleSystem->emit(explodePos, 3, Color{255, 100, 0, 255}, 200.0f, 0.5f, 4.0f);
                }
            }
        }

    }
}

void Window::draw_particles()
{
    _ParticleSystem->draw();
}

void Window::triggerEnemyDeathEffect(Vector2 position, enemyType type)
{
    Color enemyColor = ORANGE;
    switch(type) {
        case enemyType::chi: enemyColor = RED; break;
        case enemyType::mei: enemyColor = YELLOW; break;
        case enemyType::wang: enemyColor = BLUE; break;
        case enemyType::liang: enemyColor = GREEN; break;
        default: break;
    }

    _ParticleSystem->emitExplosion(position, 8, enemyColor, 350.0f, 1.0f);

    for (int i = 0; i < 2; i++) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
        std::uniform_real_distribution<float> radiusDist(0.0f, 25.0f);
        float angle = angleDist(gen);
        float r = radiusDist(gen);
        Vector2 explodePos = {position.x + cosf(angle) * r, position.y + sinf(angle) * r};
        Color lighterColor = Color{
            static_cast<unsigned char>(std::min(255, enemyColor.r + 50)),
            static_cast<unsigned char>(std::min(255, enemyColor.g + 50)),
            static_cast<unsigned char>(std::min(255, enemyColor.b + 50)),
            255
        };
        _ParticleSystem->emitExplosion(explodePos, 4, lighterColor, 300.0f, 0.8f);
    }
}

void Window::triggerBossDeathEffect(Vector2 position)
{
    SoundManager::getInstance()->PlayBossDeath();

    _ParticleSystem->emitExplosion(position, 30, PURPLE, 450.0f, 2.0f);
    for (int layer = 0; layer < 4; layer++) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
        std::uniform_real_distribution<float> radiusDist(layer * 20.0f, (layer + 1) * 30.0f);
        for (int i = 0; i < 8; i++) {
            float angle = angleDist(gen);
            float r = radiusDist(gen);
            Vector2 explodePos = {position.x + cosf(angle) * r, position.y + sinf(angle) * r};
            Color layerColor = Color{
                static_cast<unsigned char>(147 + layer * 20),
                static_cast<unsigned char>(112 + layer * 15),
                static_cast<unsigned char>(219 + layer * 10),
                255
            };
            _ParticleSystem->emitExplosion(explodePos, 10, layerColor, 400.0f, 1.5f);
        }
    }
    _ParticleSystem->emitExplosion(position, 10, Color{255, 255, 255, 255}, 500.0f, 1.0f);
}





//--------------ParticleSystem------------------
ParticleSystem* ParticleSystem::ParticleSystem_Singleton = nullptr;
ParticleSystem::ParticleSystem()
{
    particles.reserve(MAX_PARTICLES);
}

ParticleSystem* ParticleSystem::getInstance()
{
    if (ParticleSystem_Singleton == nullptr) ParticleSystem_Singleton = new ParticleSystem();
    return ParticleSystem_Singleton;
}


void ParticleSystem::update()
{
    float deltaTime = GetFrameTime();
    for (auto& p : particles) {
        if (p.isActive) {
            p.position.x += p.velocity.x * deltaTime;
            p.position.y += p.velocity.y * deltaTime;
            p.lifetime -= deltaTime;
            p.velocity.y += 200.0f * deltaTime;

            if (p.lifetime <= 0.0f) {
                p.isActive = false;
            }
        }
    }
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
            [](const Particle& p) { return !p.isActive; }),
        particles.end());
}

void ParticleSystem::draw()
{
    for (const auto& p : particles) {
        if (p.isActive) {
            float alpha = (p.lifetime / p.maxLifetime) * 255.0f;
            Color drawColor = p.color;
            drawColor.a = static_cast<unsigned char>(alpha);
            DrawCircleV(p.position, p.size, drawColor);
        }
    }
}

void ParticleSystem::emit(Vector2 position, int count, Color color, float speed, float lifetime, float size)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
    std::uniform_real_distribution<float> speedDist(speed * 0.5f, speed * 1.5f);

    for (int i = 0; i < count && particles.size() < MAX_PARTICLES; i++) {
        float angle = angleDist(gen);
        float particleSpeed = speedDist(gen);

        Particle p;
        p.position = position;
        p.velocity.x = cosf(angle) * particleSpeed;
        p.velocity.y = sinf(angle) * particleSpeed;
        p.lifetime = lifetime;
        p.maxLifetime = lifetime;
        p.color = color;
        p.size = size;
        p.isActive = true;

        particles.push_back(p);
    }
}

void ParticleSystem::emitExplosion(Vector2 position, int count, Color color, float speed, float lifetime)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
    std::uniform_real_distribution<float> speedDist(speed * 0.3f, speed * 1.7f);
    std::uniform_real_distribution<float> sizeDist(2.0f, 6.0f);

    for (int i = 0; i < count && particles.size() < MAX_PARTICLES; i++) {
        float angle = angleDist(gen);
        float particleSpeed = speedDist(gen);

        Particle p;
        p.position = position;
        p.velocity.x = cosf(angle) * particleSpeed;
        p.velocity.y = sinf(angle) * particleSpeed - 50.0f;
        p.lifetime = lifetime;
        p.maxLifetime = lifetime;
        p.color = color;
        p.size = sizeDist(gen);
        p.isActive = true;

        particles.push_back(p);
    }
}

void ParticleSystem::emitSkill(Vector2 position, Color color, float radius)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
    std::uniform_real_distribution<float> radiusDist(0.0f, radius);

    for (int i = 0; i < 30 && particles.size() < MAX_PARTICLES; i++) {
        float angle = angleDist(gen);
        float r = radiusDist(gen);

        Particle p;
        p.position.x = position.x + cosf(angle) * r;
        p.position.y = position.y + sinf(angle) * r;
        p.velocity.x = cosf(angle) * 50.0f;
        p.velocity.y = sinf(angle) * 50.0f;
        p.lifetime = 0.3f;
        p.maxLifetime = 0.3f;
        p.color = color;
        p.size = 3.0f;
        p.isActive = true;

        particles.push_back(p);
    }
}

void ParticleSystem::clear()
{
    particles.clear();
}

