#pragma once

#include "cocos2d.h"
#include <vector>

class LevelSelectScene : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(LevelSelectScene);

private:
    struct LevelItem {
        cocos2d::Label* label = nullptr;
        cocos2d::Label* starLabel = nullptr;
        int levelId = 0;
        bool unlocked = false;
    };
    std::vector<LevelItem> items_;
};
