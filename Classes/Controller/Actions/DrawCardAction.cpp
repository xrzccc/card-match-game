#include "DrawCardAction.h"

DrawCardAction::DrawCardAction() {
}

bool DrawCardAction::execute(GameState* state) {
    if (!state) return false;

    if (state->isSpareEmpty()) return false;

    // 保存旧底牌
    auto* oldBottom = state->getCurrentBottomCard();
    if (oldBottom) {
        oldBottomCardId_ = oldBottom->id;
        oldBottomCardData_ = *oldBottom;
    } else {
        oldBottomCardId_ = -1;
    }

    // 从备用堆抽一张牌
    CardData drawn = state->getSparePile().removeTop();
    if (!drawn.isValid()) return false;

    drawnCardId_ = drawn.id;
    drawnCardData_ = drawn;
    drawnCardData_.faceUp = true;

    // 旧底牌消除出局

    state->setBottomCard(drawnCardData_);

    return true;
}

bool DrawCardAction::undo(GameState* state) {
    if (!state) return false;

    // 从底牌区移除抽到的牌
    state->getBottomPile().removeCardById(drawnCardId_);

    // 把抽到的牌放回备用堆顶部
    state->getSparePile().addCard(drawnCardData_);

    // 恢复旧底牌
    if (oldBottomCardId_ >= 0) {
        oldBottomCardData_.faceUp = true;
        state->setBottomCard(oldBottomCardData_);
    } else {
        state->getBottomPile().clear();
    }

    return true;
}

std::string DrawCardAction::getDescription() const {
    return "DrawCard: drawn card#" + std::to_string(drawnCardId_)
        + ", old bottom was card#" + std::to_string(oldBottomCardId_);
}
