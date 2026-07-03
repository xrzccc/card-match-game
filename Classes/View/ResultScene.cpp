#include "ResultScene.h"
#include "Controller/GameManager.h"
#include "Controller/SaveManager.h"
#include "Controller/LevelConfigManager.h"

USING_NS_CC;

Scene* ResultScene::createScene(bool win, int score, int levelId) {
    auto* scene = Scene::create();
    auto* layer = ResultScene::create(win, score, levelId);
    scene->addChild(layer);
    return scene;
}

ResultScene* ResultScene::create(bool win, int score, int levelId) {
    auto* p = new (std::nothrow) ResultScene();
    if (p && p->initWithResult(win, score, levelId)) {
        p->autorelease();
        return p;
    }
    CC_SAFE_DELETE(p);
    return nullptr;
}

bool ResultScene::init() { return true; }

bool ResultScene::initWithResult(bool win, int score, int levelId) {
    if (!Layer::init()) return false;
    win_ = win; score_ = score; levelId_ = levelId;

    auto* bg = LayerColor::create(win ? Color4B(10, 50, 20, 255) : Color4B(50, 15, 10, 255));
    addChild(bg, -1);

    // 标题
    std::string titleText = win ? "Level Clear!" : "Game Over";
    auto* title = Label::createWithSystemFont(titleText, "Arial", 48);
    title->setPosition(Vec2(540, 1400));
    title->setTextColor(win ? Color4B(255, 215, 0, 255) : Color4B(255, 100, 80, 255));
    addChild(title);

    // 分数
    char scoreBuf[64];
    snprintf(scoreBuf, sizeof(scoreBuf), "Score: %d", score);
    auto* scoreLabel = Label::createWithSystemFont(scoreBuf, "Arial", 32);
    scoreLabel->setPosition(Vec2(540, 1200));
    scoreLabel->setTextColor(Color4B::WHITE);
    addChild(scoreLabel);

    // 存档
    if (win) {
        auto* saveMgr = SaveManager::getInstance();
        saveMgr->unlockLevel(levelId);
        saveMgr->setBestScore(levelId, score);
        // 简单评星
        int star = 1;
        auto* lvlCfg = LevelConfigManager::getInstance()->getLevel(levelId);
        if (lvlCfg) {
            if (score >= lvlCfg->stars.target3) star = 3;
            else if (score >= lvlCfg->stars.target2) star = 2;
        }
        saveMgr->setStar(levelId, star);
        // 解锁下一关
        saveMgr->unlockLevel(levelId + 1);
        saveMgr->save("save.json");

        std::string starStr = std::string(star, '*') + std::string(3-star, '-');
        auto* starLabel = Label::createWithSystemFont(starStr, "Arial", 36);
        starLabel->setPosition(Vec2(540, 1050));
        starLabel->setTextColor(Color4B(255, 215, 0, 255));
        addChild(starLabel);
    }

    // 按钮
    auto* nextLabel = Label::createWithSystemFont(win ? "[ Next Level ]" : "[ Retry ]", "Arial", 30);
    nextLabel->setPosition(Vec2(340, 700));
    nextLabel->setTextColor(Color4B(200, 255, 200, 255));
    addChild(nextLabel);

    auto* backLabel = Label::createWithSystemFont("[ Level Select ]", "Arial", 30);
    backLabel->setPosition(Vec2(740, 700));
    backLabel->setTextColor(Color4B(200, 220, 255, 255));
    addChild(backLabel);

    auto* listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = [this, win](Touch* t, Event*) -> bool {
        Vec2 p = t->getLocation();
        if (p.y > 650 && p.y < 750) {
            if (p.x < 540) {
                // Next / Retry
                if (win) {
                    GameManager::getInstance()->goToGame(levelId_ + 1);
                } else {
                    GameManager::getInstance()->goToGame(levelId_);
                }
            } else {
                // Level Select
                GameManager::getInstance()->goToLevelSelect();
            }
            return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}
