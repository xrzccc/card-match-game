#include "GameManager.h"
#include "LevelConfigManager.h"
#include "SaveManager.h"
#include "View/MainMenuScene.h"
#include "View/LevelSelectScene.h"
#include "View/GameScene.h"
#include "View/ResultScene.h"

USING_NS_CC;

GameManager* GameManager::getInstance() {
    static GameManager inst;
    return &inst;
}

bool GameManager::init() {
    // 加载关卡索引
    if (!LevelConfigManager::getInstance()->loadIndex("levels/level_index.json")) {
        CCLOG("GameManager: failed to load level index");
        return false;
    }

    // 加载存档（首次运行无文件，不报错）
    SaveManager::getInstance()->load("save.json");

    // 第 1 关默认解锁
    SaveManager::getInstance()->unlockLevel(1);

    return true;
}

void GameManager::goToMainMenu() {
    auto* scene = MainMenuScene::createScene();
    Director::getInstance()->replaceScene(scene);
}

void GameManager::goToLevelSelect() {
    auto* scene = LevelSelectScene::createScene();
    Director::getInstance()->replaceScene(scene);
}

void GameManager::goToGame(int levelId) {
    currentLevelId_ = levelId;
    auto* scene = GameScene::createScene();
    Director::getInstance()->replaceScene(scene);
}

void GameManager::goToResult(bool win, int score) {
    auto* scene = ResultScene::createScene(win, score, currentLevelId_);
    Director::getInstance()->replaceScene(scene);
}
