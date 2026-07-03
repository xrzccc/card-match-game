#pragma once

#include "CardAction.h"

/**
 * ReplaceBottomAction — 手牌直接替换底牌
 *
 * 场景（需求1）：点击手牌区的 ♥A，
 * ♥A 成为新的底牌，原底牌 ♣4 回到手牌区（或备用区）。
 *
 * 执行前保存：
 *   - newCardId_：要替换上去的牌
 *   - oldBottomCard_：原来的底牌（用于回退）
 */
class ReplaceBottomAction : public CardAction {
public:
    /**
     * @param newCardId     要设为底牌的卡牌 id
     * @param sourcePile    卡牌来源牌堆（通常是 MAIN）
     */
    ReplaceBottomAction(int newCardId, PileData::Type sourcePile);

    bool execute(GameState* state) override;
    bool undo(GameState* state) override;

    std::string getDescription() const override;
    Type getType() const override { return Type::REPLACE_BOTTOM; }

    // ── 查询接口（供 View 层播放动画） ──

    /** 被替换上来的新底牌 id */
    int getNewCardId() const { return newCardId_; }

    /** 被替换掉的旧底牌 id（-1 表示原来无底牌） */
    int getOldBottomCardId() const { return oldBottomCardId_; }

    /** 旧底牌的去向（回退时新底牌应回到哪个牌堆） */
    PileData::Type getSourcePile() const { return sourcePile_; }

private:
    int newCardId_;
    int oldBottomCardId_ = -1;
    PileData::Type sourcePile_;

    // 保存旧底牌的完整数据（用于回退时还原）
    CardData oldBottomCardData_;
    // 保存新牌的完整数据
    CardData newCardData_;
};
