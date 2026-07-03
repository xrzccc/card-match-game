#include "MatchCardAction.h"

MatchCardAction::MatchCardAction(int matchedCardId, const cocos2d::Vec2& fromPosition,
                                  int comboBefore, int scoreAdded)
    : matchedCardId_(matchedCardId)
    , fromPosition_(fromPosition)
    , comboBefore_(comboBefore)
    , scoreAdded_(scoreAdded)
{
}

bool MatchCardAction::execute(GameState* state) {
    if (!state) return false;

    // 1. 保存旧底牌
    auto* oldBottom = state->getCurrentBottomCard();
    if (oldBottom) {
        oldBottomCardId_ = oldBottom->id;
        oldBottomCardData_ = *oldBottom;
    }

    // 2. 找到被匹配的牌
    auto* card = state->findCard(matchedCardId_);
    if (!card) return false;
    matchedCardData_ = *card;

    // 3. 保存被匹配牌压住的牌列表（undo 时恢复覆盖关系）
    coveredByMatchCard_ = card->covers;

    // 4. 从主牌区移除
    state->removeCard(matchedCardId_);
    // 旧底牌消除
    if (oldBottomCardId_ >= 0) state->removeCard(oldBottomCardId_);

    // 5. 更新覆盖关系：所有被 matchedCard 压住的牌解除覆盖
    revealedCardIds_ = state->updateCoverAfterRemove(matchedCardId_);

    // 6. 匹配牌成为新底牌
    CardData newBottom = matchedCardData_;
    newBottom.faceUp = true;
    state->setBottomCard(newBottom);

    return true;
}

bool MatchCardAction::undo(GameState* state) {
    if (!state) return false;

    // 1. 从底牌区移除
    state->getBottomPile().removeCardById(matchedCardId_);

    // 2. 匹配牌恢复
    state->restoreCard(matchedCardId_);
    // 恢复覆盖关系
    auto* mc = state->findCard(matchedCardId_);
    if (mc) mc->covers = coveredByMatchCard_;

    // 3. 恢复被翻开的牌（重新加回覆盖关系）
    for (int cardId : revealedCardIds_) {
        auto* c = state->findCard(cardId);
        if (c) {
            c->coveredBy.push_back(matchedCardId_);
            c->faceUp = false;
        }
    }

    // 4. 恢复旧底牌
    if (oldBottomCardId_ >= 0) {
        oldBottomCardData_.faceUp = true;
        state->setBottomCard(oldBottomCardData_);
    } else {
        state->getBottomPile().clear();
    }

    return true;
}

std::string MatchCardAction::getDescription() const {
    return "MatchCard: card#" + std::to_string(matchedCardId_)
        + " old bottom=" + std::to_string(oldBottomCardId_);
}
