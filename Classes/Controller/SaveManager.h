#pragma once

#include <string>
#include "Model/SaveData.h"

/**
 * SaveManager — 玩家存档管理
 *
 * 启动时从 save.json 加载，退出时写回。
 * 管理解锁、星级、最高分。
 */
class SaveManager {
public:
    static SaveManager* getInstance();

    bool load(const std::string& filePath);
    bool save(const std::string& filePath);

    LevelSaveData* getSave(int levelId);
    const SaveData& getData() const { return data_; }

    bool isUnlocked(int levelId) const;
    void unlockLevel(int levelId);
    void setStar(int levelId, int star);
    void setBestScore(int levelId, int score);

    /** 确保存档中有该关卡记录（新关卡自动添加，默认锁定） */
    void ensureLevel(int levelId);

private:
    SaveData data_;
};
