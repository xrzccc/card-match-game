#include "MainMenuScene.h"
#include "Controller/GameManager.h"

USING_NS_CC;

Scene* MainMenuScene::createScene() {
    auto* scene = Scene::create();
    scene->addChild(MainMenuScene::create());
    return scene;
}

bool MainMenuScene::init() {
    if (!Layer::init()) return false;

    // 背景
    auto* bg = LayerColor::create(Color4B(15, 50, 25, 255));
    addChild(bg, -1);

    // 标题
    auto* title = Label::createWithSystemFont("Card Match", "Arial", 52);
    title->setPosition(Vec2(540, 1400));
    title->setTextColor(Color4B::WHITE);
    addChild(title);

    // 开始按钮
    auto* startLabel = Label::createWithSystemFont("[ Start Game ]", "Arial", 36);
    startLabel->setPosition(Vec2(540, 900));
    startLabel->setTextColor(Color4B(255, 220, 100, 255));
    addChild(startLabel);

    auto* listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = [](Touch* t, Event*) -> bool {
        Vec2 p = t->getLocation();
        if (p.y > 850 && p.y < 950) {
            GameManager::getInstance()->goToLevelSelect();
            return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}
