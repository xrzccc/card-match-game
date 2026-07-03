#pragma once

#include "cocos2d.h"

class ResultScene : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene(bool win, int score, int levelId);
    virtual bool init() override;

    static ResultScene* create(bool win, int score, int levelId);

private:
    bool win_ = false;
    int  score_ = 0;
    int  levelId_ = 1;
    bool initWithResult(bool win, int score, int levelId);
};
