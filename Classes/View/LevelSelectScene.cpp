#include "LevelSelectScene.h"
#include "Controller/GameManager.h"
#include "Controller/LevelConfigManager.h"
#include "Controller/SaveManager.h"

USING_NS_CC;

Scene* LevelSelectScene::createScene() {
    auto* scene = Scene::create();
    scene->addChild(LevelSelectScene::create());
    return scene;
}

bool LevelSelectScene::init() {
    if (!Layer::init()) return false;

    auto* bg = LayerColor::create(Color4B(15, 50, 25, 255));
    addChild(bg, -1);

    auto* title = Label::createWithSystemFont("Select Level", "Arial", 42);
    title->setPosition(Vec2(540, 1900));
    title->setTextColor(Color4B::WHITE);
    addChild(title);

    auto* configMgr = LevelConfigManager::getInstance();
    auto* saveMgr   = SaveManager::getInstance();
    int count = configMgr->getLevelCount();

    // 动态生成按钮 — 每行 3 个
    const float startY = 1750.0f;
    const float cellW  = 300.0f, cellH = 180.0f;
    const float cols[3] = { 220.0f, 540.0f, 860.0f };

    items_.clear();
    for (int i = 0; i < count; ++i) {
        auto* cfg = configMgr->getLevel(i + 1);
        if (!cfg) continue;

        int row = i / 3, col = i % 3;
        float cx = cols[col];
        float cy = startY - row * (cellH + 20.0f);

        // 背景底板
        auto* panel = DrawNode::create();
        Vec2 verts[] = { {cx-cellW/2,cy-cellH/2}, {cx+cellW/2,cy-cellH/2},
                         {cx+cellW/2,cy+cellH/2}, {cx-cellW/2,cy+cellH/2} };
        bool unlocked = saveMgr->isUnlocked(cfg->meta.id);
        Color4F panelColor = unlocked ? Color4F(0.1f, 0.3f, 0.15f, 1)
                                      : Color4F(0.15f, 0.15f, 0.15f, 0.7f);
        panel->drawPolygon(verts, 4, panelColor, 1, Color4F(0.3f, 0.5f, 0.3f, 1));
        addChild(panel, 0);

        // 关卡名称
        std::string labelText = unlocked ? std::to_string(cfg->meta.id) + ". " + cfg->meta.name
                                         : std::to_string(cfg->meta.id) + ". Locked";
        auto* label = Label::createWithSystemFont(labelText, "Arial", 24);
        label->setPosition(Vec2(cx, cy + 30));
        label->setTextColor(unlocked ? Color4B::WHITE : Color4B(128,128,128,255));
        addChild(label, 1);

        // 星级
        LevelSaveData* sd = saveMgr->getSave(cfg->meta.id);
        int stars = sd ? sd->star : 0;
        std::string starStr = unlocked ? std::string(stars, '*') + std::string(3-stars, '-')
                                       : "---";
        auto* starLabel = Label::createWithSystemFont(starStr, "Arial", 28);
        starLabel->setPosition(Vec2(cx, cy - 15));
        starLabel->setTextColor(unlocked ? Color4B(255, 215, 0, 255) : Color4B(80,80,80,255));
        addChild(starLabel, 1);

        // 触摸区域
        items_.push_back({label, starLabel, cfg->meta.id, unlocked});

        // 为每个格子创建触摸监听
        auto* listener = EventListenerTouchOneByOne::create();
        int lvlId = cfg->meta.id;
        bool lvlUnlocked = unlocked;
        listener->onTouchBegan = [this, cx, cy, cellW, cellH, lvlId, lvlUnlocked](Touch* t, Event*) -> bool {
            Vec2 p = t->getLocation();
            if (p.x > cx - cellW/2 && p.x < cx + cellW/2 &&
                p.y > cy - cellH/2 && p.y < cy + cellH/2) {
                if (lvlUnlocked) {
                    GameManager::getInstance()->goToGame(lvlId);
                }
                return true;
            }
            return false;
        };
        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
    }

    return true;
}
