#pragma once

#include <map>
#include "cocos2d.h"
#include "Model/GameState.h"
#include "CardSprite.h"

/**
 * PileView — 牌堆/区域视图
 *
 * 布局模式：
 *   BOARD  — 数据驱动：每张牌放在 CardData.position 指定位置
 *   SINGLE — 单张（底牌区）
 *   STACK  — 堆叠（备用牌堆）
 */
class PileView : public cocos2d::Node {
public:
    enum class LayoutMode {
        BOARD,
        SINGLE,
        STACK
    };

    using CardTouchCallback = std::function<void(int cardId)>;

    static PileView* create(LayoutMode mode);

    bool init(LayoutMode mode);

    /** 从 GameState 的主牌区数据重建视图 */
    void rebuildBoard(const GameState& state);

    /** 从单个 PileData 重建（底牌/备用堆） */
    void rebuildFromData(const PileData& pileData);

    CardSprite* getCardSprite(int cardId) const;
    cocos2d::Vec2 getCardPosition(int cardId) const;

    void setOnCardTouched(CardTouchCallback cb) { onCardTouched_ = std::move(cb); }

    void animateCardTo(int cardId, const cocos2d::Vec2& targetPos, float duration = 0.25f);
    void animateCardTo(int cardId, const cocos2d::Vec2& targetPos,
                       std::function<void()> onComplete, float duration = 0.25f);

private:
    LayoutMode mode_ = LayoutMode::BOARD;
    std::map<int, CardSprite*> cardSprites_;
    CardTouchCallback onCardTouched_;

    float cardOffsetY_ = 40.0f;

    void onCardTouchedHandler(int cardId);
    void layoutBoard(const GameState& state);
    void layoutSingle(const PileData& pileData);
    void layoutStack(const PileData& pileData);
};
