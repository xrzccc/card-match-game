#pragma once

#include <vector>
#include <string>

/** 单关存档 */
struct LevelSaveData {
    int  id = 0;
    bool unlocked = false;
    int  star = 0;         // 0-3
    int  bestScore = 0;
};

/** 全局存档 */
struct SaveData {
    int version = 1;
    std::vector<LevelSaveData> levels;
};
