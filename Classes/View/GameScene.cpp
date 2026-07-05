#include "GameScene.h"
#include "Controller/GameManager.h"
#include "Controller/LevelConfigManager.h"
#include "View/ResultScene.h"

USING_NS_CC;

const float GameScene::MAIN_AREA_TOP    = 2080.0f;
const float GameScene::MAIN_AREA_BOTTOM = 580.0f;

Scene* GameScene::createScene() {
    auto* scene = Scene::create();
    auto* layer = GameScene::create();
    scene->addChild(layer);
    return scene;
}

bool GameScene::init() {
    if (!Layer::init()) return false;

    createBackground();
    createBoardArea();
    createBottomPileArea();
    createSparePileArea();
    createUI();

    controller_.setOnActionExecuted([this](CardAction* a) { onActionExecuted(a); });
    controller_.setOnActionUndone([this](CardAction* a) { onActionUndone(a); });
    controller_.setOnGameOver([this](bool w) { onGameOver(w); });

    initGame();
    return true;
}

// ═══════════════════════════════════════════════════════════
// 创建区域
// ═══════════════════════════════════════════════════════════

void GameScene::createBackground() {
    auto* bg = LayerColor::create(Color4B(15, 60, 30, 255));
    this->addChild(bg, -10);

    auto* mainBg = LayerColor::create(Color4B(20, 75, 35, 255), 1080, 1500);
    mainBg->setPosition(Vec2(0, MAIN_AREA_BOTTOM));
    this->addChild(mainBg, -9);

    auto* bottomBg = LayerColor::create(Color4B(12, 45, 22, 255), 1080, 580);
    bottomBg->setPosition(Vec2(0, 0));
    this->addChild(bottomBg, -9);

    auto* line = DrawNode::create();
    line->drawLine(Vec2(0, MAIN_AREA_BOTTOM), Vec2(1080, MAIN_AREA_BOTTOM),
                   Color4F(0.9f, 0.85f, 0.6f, 0.5f));
    this->addChild(line, -8);
}

void GameScene::createBoardArea() {
    boardView_ = PileView::create(PileView::LayoutMode::BOARD);
    boardView_->setContentSize(Size(1080, 1500));
    boardView_->setPosition(Vec2(0, MAIN_AREA_BOTTOM));
    boardView_->setOnCardTouched([this](int cardId) { onCardTouched(cardId); });
    this->addChild(boardView_, 0);
}

void GameScene::createBottomPileArea() {
    bottomPileView_ = PileView::create(PileView::LayoutMode::SINGLE);
    bottomPileView_->setContentSize(Size(400, 400));
    bottomPileView_->setPosition(Vec2(200, 100));
    this->addChild(bottomPileView_, 1);
}

void GameScene::createSparePileArea() {
    sparePileView_ = PileView::create(PileView::LayoutMode::STACK);
    sparePileView_->setContentSize(Size(200, 400));
    sparePileView_->setPosition(Vec2(780, 100));
    this->addChild(sparePileView_, 1);
}

void GameScene::createUI() {
    lblTitle_ = Label::createWithSystemFont("Card Match", "Arial", 36);
    lblTitle_->setPosition(Vec2(540, MAIN_AREA_TOP - 30));
    lblTitle_->setTextColor(Color4B::WHITE);
    this->addChild(lblTitle_, 10);

    // 右上角 Menu 按钮
    auto* menuBtn = Label::createWithSystemFont("[ Menu ]", "Arial", 26);
    menuBtn->setPosition(Vec2(960, MAIN_AREA_TOP - 30));
    menuBtn->setTextColor(Color4B(220, 220, 200, 255));
    this->addChild(menuBtn, 10);
    auto* menuListener = EventListenerTouchOneByOne::create();
    menuListener->onTouchBegan = [this](Touch* t, Event*) -> bool {
        Vec2 p = t->getLocation();
        if (p.x > 880 && p.x < 1040 && p.y > MAIN_AREA_TOP - 55 && p.y < MAIN_AREA_TOP) {
            showMenuPopup(); return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(menuListener, this);

    auto* undoLabel = Label::createWithSystemFont("< Undo", "Arial", 26);
    undoLabel->setPosition(Vec2(90, 520));
    undoLabel->setTextColor(Color4B(220, 220, 200, 255));
    this->addChild(undoLabel, 10);

    auto* undoListener = EventListenerTouchOneByOne::create();
    undoListener->onTouchBegan = [this](Touch* t, Event*) -> bool {
        Vec2 p = t->getLocation();
        if (p.x < 180 && p.y > 480 && p.y < 560) {
            onUndoButtonClicked();
            return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(undoListener, this);

    // +Card 按钮：加牌到备用堆底部
    auto* addLabel = Label::createWithSystemFont("+ Card", "Arial", 26);
    addLabel->setPosition(Vec2(700, 520));
    addLabel->setTextColor(Color4B(220, 220, 200, 255));
    this->addChild(addLabel, 10);

    auto* addListener = EventListenerTouchOneByOne::create();
    addListener->onTouchBegan = [this](Touch* t, Event*) -> bool {
        Vec2 p = t->getLocation();
        if (p.x > 640 && p.x < 780 && p.y > 490 && p.y < 550) {
            onAddToSpare();
            return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(addListener, this);

    // 点击备用牌堆区域：抽牌
    auto* drawListener = EventListenerTouchOneByOne::create();
    drawListener->onTouchBegan = [this](Touch* t, Event*) -> bool {
        Vec2 p = t->getLocation();
        if (p.x > 780 && p.x < 1000 && p.y > 80 && p.y < 500) {
            onDrawButtonClicked();
            return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(drawListener, this);

    lblStatus_ = Label::createWithSystemFont("", "Arial", 30);
    lblStatus_->setAnchorPoint(Vec2(0, 0));
    lblStatus_->setPosition(Vec2(20, 20));
    lblStatus_->setTextColor(Color4B(255, 255, 200, 255));
    this->addChild(lblStatus_, 10);
}

void GameScene::initGame() {
    int levelId = GameManager::getInstance()->getCurrentLevelId();
    auto* cfg = LevelConfigManager::getInstance()->getLevel(levelId);
    if (cfg) {
        LayoutConfig layout = LevelConfigManager::getInstance()->loadLayout(levelId);
        controller_.loadLevel(cfg->gameplay, layout);
    } else {
        controller_.newGame(28);  // 后备
    }
    onStateChanged();
}

// ═══════════════════════════════════════════════════════════
// 状态变更
// ═══════════════════════════════════════════════════════════

void GameScene::onStateChanged() {
    controller_.updateFaceUpState();

    const auto& state = controller_.getState();
    boardView_->rebuildBoard(state);
    bottomPileView_->rebuildFromData(state.getBottomPile());
    sparePileView_->rebuildFromData(state.getSparePile());

    char buf[128];
    snprintf(buf, sizeof(buf), "Cards: %zu    Spare: %zu    Score: %d    Combo: x%d",
             state.getTotalMainCards(), state.getSparePile().size(),
             controller_.getScore(), controller_.getCombo());
    lblStatus_->setString(buf);
}

void GameScene::onActionExecuted(CardAction*) { onStateChanged(); }
void GameScene::onActionUndone(CardAction*)   { onStateChanged(); }

void GameScene::onGameOver(bool isWin) {
    auto* label = Label::createWithSystemFont(
        isWin ? "YOU WIN!" : "No Moves",
        "Arial", 56);
    label->setPosition(Vec2(540, 1040));
    label->setTextColor(isWin ? Color4B(255, 215, 0, 255) : Color4B(255, 100, 80, 255));
    this->addChild(label, 20);

    auto* tapLabel = Label::createWithSystemFont("[ Tap to continue ]", "Arial", 28);
    tapLabel->setPosition(Vec2(540, 900));
    tapLabel->setTextColor(Color4B(200, 200, 200, 255));
    this->addChild(tapLabel, 20);

    auto* listener = EventListenerTouchOneByOne::create();
    int score = controller_.getScore();
    bool win = isWin;
    listener->onTouchBegan = [win, score](Touch*, Event*) -> bool {
        GameManager::getInstance()->goToResult(win, score);
        return true;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

// ═══════════════════════════════════════════════════════════
// 事件处理
// ═══════════════════════════════════════════════════════════

void GameScene::onCardTouched(int cardId) {
    const CardData* card = controller_.getState().findCard(cardId);
    if (!card) return;
    Vec2 pos = boardView_->getCardPosition(cardId);
    Vec2 worldPos = boardView_->convertToWorldSpace(pos);
    controller_.onBoardCardClicked(cardId, worldPos);
}

void GameScene::onUndoButtonClicked() { controller_.onUndo(); }
void GameScene::onDrawButtonClicked() { controller_.onDrawFromSpare(); }
void GameScene::onAddToSpare()       { controller_.onAddToSpare(); }
void GameScene::updateButtonStates() {}

void GameScene::showMenuPopup() {
    if (menuOverlay_) return;
    menuOverlay_ = Node::create();
    this->addChild(menuOverlay_, 100);

    // 半透明遮罩
    auto* shade = LayerColor::create(Color4B(0, 0, 0, 180));
    shade->setContentSize(Size(1080, 2080));
    menuOverlay_->addChild(shade, 0);
    shade->setTouchEnabled(true);  // 阻止触摸穿透
    auto* blockListener = EventListenerTouchOneByOne::create();
    blockListener->onTouchBegan = [](Touch*, Event*) -> bool { return true; };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(blockListener, shade);

    // 弹窗背景
    float cx = 540, cy = 1040, pw = 400, ph = 280;
    auto* panel = DrawNode::create();
    Vec2 verts[] = {{cx-pw/2,cy-ph/2},{cx+pw/2,cy-ph/2},{cx+pw/2,cy+ph/2},{cx-pw/2,cy+ph/2}};
    panel->drawPolygon(verts, 4, Color4F(0.1f, 0.25f, 0.1f, 0.95f), 2, Color4F(0.4f, 0.7f, 0.4f, 1));
    menuOverlay_->addChild(panel, 1);

    // Level Select
    auto* lsLabel = Label::createWithSystemFont("Level Select", "Arial", 30);
    lsLabel->setPosition(Vec2(cx, cy + 60));
    lsLabel->setTextColor(Color4B::WHITE);
    menuOverlay_->addChild(lsLabel, 2);

    // Restart
    auto* reLabel = Label::createWithSystemFont("Restart", "Arial", 30);
    reLabel->setPosition(Vec2(cx, cy));
    reLabel->setTextColor(Color4B::WHITE);
    menuOverlay_->addChild(reLabel, 2);

    // Cancel
    auto* cancelLabel = Label::createWithSystemFont("Cancel", "Arial", 24);
    cancelLabel->setPosition(Vec2(cx, cy - 80));
    cancelLabel->setTextColor(Color4B(180, 180, 180, 255));
    menuOverlay_->addChild(cancelLabel, 2);

    // 触摸选择
    auto* selListener = EventListenerTouchOneByOne::create();
    selListener->onTouchBegan = [this, cx, cy, pw](Touch* t, Event*) -> bool {
        Vec2 p = t->getLocation();
        // Level Select: y ~ cy+40 to cy+80
        if (p.y > cy + 40 && p.y < cy + 85) {
            hideMenuPopup();
            GameManager::getInstance()->goToLevelSelect();
            return true;
        }
        // Restart: y ~ cy-20 to cy+25
        if (p.y > cy - 20 && p.y < cy + 25) {
            int levelId = GameManager::getInstance()->getCurrentLevelId();
            hideMenuPopup();
            GameManager::getInstance()->goToGame(levelId);
            return true;
        }
        // Cancel / outside
        if (p.y < cy - 60 || p.y > cy + 90 || p.x < cx - pw/2 || p.x > cx + pw/2) {
            hideMenuPopup();
            return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(selListener, menuOverlay_);
}

void GameScene::hideMenuPopup() {
    if (menuOverlay_) {
        menuOverlay_->removeFromParent();
        menuOverlay_ = nullptr;
    }
}
