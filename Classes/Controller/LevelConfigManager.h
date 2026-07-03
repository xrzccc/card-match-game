#pragma once

#include <vector>
#include "Model/LevelConfig.h"

/**
 * LevelConfigManager — 关卡配置管理（只读）
 *
 * 启动时从 level_index.json 加载所有关卡的 meta + gameplay + stars。
 * 加新关卡只需改 JSON，不动 C++。
 */
class LevelConfigManager {
public:
    static LevelConfigManager* getInstance();

    /** 从关卡索引 JSON 加载 */
    bool loadIndex(const std::string& filePath);

    /** 获取关卡元数据（LevelSelect 界面用） */
    const LevelConfig* getLevel(int id) const;
    int getLevelCount() const { return (int)levels_.size(); }

    /** 加载指定关卡的牌局布局 JSON */
    LayoutConfig loadLayout(int levelId) const;

    const std::vector<LevelConfig>& getAllLevels() const { return levels_; }

private:
    std::vector<LevelConfig> levels_;
};
