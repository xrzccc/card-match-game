#pragma once

#include <string>
#include <vector>
#include "cocos2d.h"

// ═══════════════════════════════════════════════════════════
// 三层信息分离：meta（界面用）/ gameplay（游戏用）/ stars（评星）
// ═══════════════════════════════════════════════════════════

struct LevelMeta {
    int id = 0;
    std::string name;
    std::string iconName;  // 缩略图（可选）
};

struct LevelGameplay {
    std::string layoutFile;   // 指向牌局 JSON 文件
    bool enableUndo = true;
    int  deckCount = 24;      // 备用堆牌数
    int  timeLimit = 0;       // 限时（秒），0=不限
};

struct LevelStars {
    int target1 = 500;
    int target2 = 1000;
    int target3 = 2000;
};

struct LevelConfig {
    LevelMeta     meta;
    LevelGameplay gameplay;
    LevelStars    stars;
};

// ═══════════════════════════════════════════════════════════
// 牌局布局配置（单关 JSON 文件内容）
// ═══════════════════════════════════════════════════════════

struct CardConfig {
    int id = 0;
    int value = 1;
    int suit = 0;
    std::string type;
    float x = 0, y = 0;
    bool faceUp = false;
    std::vector<int> coveredBy;
    std::vector<int> covers;
};

struct LayoutConfig {
    std::string name;
    std::string templateName;
    int totalCards = 0;
    struct Params {
        int rows = 0;
        float startX = 0, startY = 0;
        float spacingX = 0, spacingY = 0;
    } params;
    std::vector<CardConfig> cards;
};
