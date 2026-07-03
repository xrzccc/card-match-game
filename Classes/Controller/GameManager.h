#pragma once

#include "cocos2d.h"

/**
 * GameManager — 全局游戏管理器（单例）
 *
 * 职责：
 *   1. 持有 LevelConfigManager / SaveManager
 *   2. 管理 currentLevelId
 *   3. 场景切换：MainMenu ↔ LevelSelect ↔ Game ↔ Result
 */
class GameManager {
public:
    static GameManager* getInstance();

    /** 初始化：加载关卡索引和存档 */
    bool init();

    /** 当前关卡 ID */
    int  getCurrentLevelId() const { return currentLevelId_; }
    void setCurrentLevelId(int id)  { currentLevelId_ = id; }

    /** 场景切换 */
    void goToMainMenu();
    void goToLevelSelect();
    void goToGame(int levelId);
    void goToResult(bool win, int score = 0);

private:
    int currentLevelId_ = 1;
};
