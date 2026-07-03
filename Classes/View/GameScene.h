#pragma once

#include "cocos2d.h"
#include "Controller/GameController.h"
#include "PileView.h"

class GameScene : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(GameScene);

private:
    GameController controller_;

    PileView* boardView_ = nullptr;       // 主牌区（数据驱动布局）
    PileView* bottomPileView_ = nullptr;  // 底牌区
    PileView* sparePileView_ = nullptr;   // 备用牌区
    cocos2d::Label* lblStatus_ = nullptr;
    cocos2d::Label* lblTitle_ = nullptr;
    cocos2d::Node* menuOverlay_ = nullptr;  // 菜单浮层

    void showMenuPopup();
    void hideMenuPopup();

    static const float MAIN_AREA_TOP;
    static const float MAIN_AREA_BOTTOM;

    void createBackground();
    void createBoardArea();
    void createBottomPileArea();
    void createSparePileArea();
    void createUI();
    void initGame();

    void onStateChanged();
    void onActionExecuted(CardAction* action);
    void onActionUndone(CardAction* action);
    void onGameOver(bool isWin);

    void onCardTouched(int cardId);
    void onUndoButtonClicked();
    void onDrawButtonClicked();
    void onAddToSpare();

    void updateButtonStates();
};
