#pragma once

#include <functional>
#include "cocos2d.h"
#include "Model/GameState.h"
#include "Model/LevelConfig.h"
#include "Model/CardData.h"
#include "MatchRule.h"
#include "ActionManager.h"
#include "Actions/CardAction.h"

class GameController {
public:
    using StateCallback = std::function<void()>;
    using ActionCallback = std::function<void(CardAction*)>;
    using GameOverCallback = std::function<void(bool isWin)>;

    GameController();
    ~GameController();

    /** 从关卡配置加载游戏 */
    void loadLevel(const LevelGameplay& gameplay, const LayoutConfig& layout);

    /** 兼容旧 API：加载默认 column 布局 */
    void newGame(int cardCount = 28);

    const GameState& getState() const { return state_; }

    // 用户操作
    bool onBoardCardClicked(int cardId, const cocos2d::Vec2& position);
    bool onDrawFromSpare();
    bool onAddToSpare();
    bool onUndo();
    bool canUndo() const { return actionManager_.canUndo(); }

    // 查询
    bool canMatchCard(int cardId) const;
    std::vector<int> getMatchableCardIds() const;
    bool isGameOver() const { return state_.isGameOver(); }
    bool isWin() const { return state_.isWin(); }

    void updateFaceUpState();

    // 分数系统
    int getScore() const { return totalScore_; }
    int getCombo() const { return comboCount_; }
    void addScore(int p) { totalScore_ += p; if (totalScore_ < 0) totalScore_ = 0; }
    void incCombo()   { comboCount_++; }
    void resetCombo() { comboCount_ = 0; }
    void setCombo(int c) { comboCount_ = c; }

    // 回调
    void setOnStateChanged(StateCallback cb) { onStateChanged_ = std::move(cb); }
    void setOnActionExecuted(ActionCallback cb) { onActionExecuted_ = std::move(cb); }
    void setOnActionUndone(ActionCallback cb) { onActionUndone_ = std::move(cb); }
    void setOnGameOver(GameOverCallback cb) { onGameOver_ = std::move(cb); }

private:
    GameState state_;
    MatchRule matchRule_;
    ActionManager actionManager_;

    int totalScore_ = 0;
    int comboCount_ = 0;

    StateCallback onStateChanged_;
    ActionCallback onActionExecuted_;
    ActionCallback onActionUndone_;
    GameOverCallback onGameOver_;

    std::vector<CardData> createShuffledDeck();
    void distributeToColumns(int cardCount, const std::vector<CardData>& deck);
    void notifyStateChanged();
    void checkGameOver();
};
