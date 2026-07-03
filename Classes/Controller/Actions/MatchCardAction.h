#pragma once

#include "CardAction.h"
#include "cocos2d.h"

class MatchCardAction : public CardAction {
public:
    MatchCardAction(int matchedCardId, const cocos2d::Vec2& fromPosition,
                    int comboBefore = 0, int scoreAdded = 0);

    bool execute(GameState* state) override;
    bool undo(GameState* state) override;

    std::string getDescription() const override;
    Type getType() const override { return Type::MATCH_CARD; }

    int getMatchedCardId() const { return matchedCardId_; }
    int getOldBottomCardId() const { return oldBottomCardId_; }
    int getScoreAdded() const { return scoreAdded_; }
    int getComboBefore() const { return comboBefore_; }
    cocos2d::Vec2 getFromPosition() const { return fromPosition_; }

private:
    int matchedCardId_;
    int oldBottomCardId_ = -1;
    cocos2d::Vec2 fromPosition_;

    CardData matchedCardData_;
    CardData oldBottomCardData_;

    // undo 时恢复：哪些牌的覆盖关系被我们改过
    std::vector<int> revealedCardIds_;
    // 被匹配牌覆盖的牌的 id 列表（undo 时恢复覆盖关系）
    std::vector<int> coveredByMatchCard_;

    int comboBefore_ = 0;   // 执行前 combo
    int scoreAdded_ = 0;    // 本次加分（回退扣回）
};
