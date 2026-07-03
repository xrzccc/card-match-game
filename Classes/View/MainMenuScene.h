#pragma once

#include "cocos2d.h"

class MainMenuScene : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(MainMenuScene);
};
