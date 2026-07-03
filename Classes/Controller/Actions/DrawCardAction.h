#pragma once

#include "CardAction.h"

/**
 * DrawCardAction — 从备用牌堆抽牌
 *
 * 场景：当主牌区无可匹配的牌时，玩家从备用堆抽一张牌，
 * 抽到的牌成为新底牌。
 *
 * 执行前保存：
 *   - drawnCard_：抽到的牌
 *   - oldBottomCardData_：原底牌
 */
class DrawCardAction : public CardAction {
public:
    DrawCardAction();

    bool execute(GameState* state) override;
    bool undo(GameState* state) override;

    std::string getDescription() const override;
    Type getType() const override { return Type::DRAW_CARD; }

    // ── 查询接口 ──

    int getDrawnCardId() const { return drawnCardId_; }
    int getOldBottomCardId() const { return oldBottomCardId_; }

private:
    int drawnCardId_ = -1;
    int oldBottomCardId_ = -1;

    CardData drawnCardData_;
    CardData oldBottomCardData_;
};
