#include "ReplaceBottomAction.h"

ReplaceBottomAction::ReplaceBottomAction(int newCardId, PileData::Type sourcePile)
    : newCardId_(newCardId)
    , sourcePile_(sourcePile)
{
}

bool ReplaceBottomAction::execute(GameState* state) {
    if (!state) return false;

    // 1. 保存旧底牌数据（用于 undo）
    auto* oldBottom = state->getCurrentBottomCard();
    if (oldBottom) {
        oldBottomCardId_ = oldBottom->id;
        oldBottomCardData_ = *oldBottom;
    } else {
        oldBottomCardId_ = -1;
        oldBottomCardData_ = CardData();
    }

    // 2. 从来源牌堆找到新牌
    PileData* sourcePile = nullptr;
    switch (sourcePile_) {
        case PileData::Type::MAIN:   sourcePile = nullptr; break;  // 3列模式下不用
        case PileData::Type::BOTTOM: sourcePile = &state->getBottomPile(); break;
        case PileData::Type::SPARE:  sourcePile = &state->getSparePile(); break;
    }
    if (!sourcePile) return false;

    const CardData* newCard = sourcePile->findCardById(newCardId_);
    if (!newCard) return false;
    newCardData_ = *newCard;

    // 3. 从来源牌堆移除新牌
    sourcePile->removeCardById(newCardId_);

    // 4. 如果旧底牌存在，把它放回来源牌堆
    if (oldBottomCardId_ >= 0) {
        oldBottomCardData_.removed = false;
        sourcePile->addCard(oldBottomCardData_);
    }

    // 5. 将新牌设为底牌
    CardData newBottom = newCardData_;
    newBottom.faceUp = true;
    newBottom.removed = false;
    state->setBottomCard(newBottom);

    return true;
}

bool ReplaceBottomAction::undo(GameState* state) {
    if (!state) return false;

    // 1. 把当前底牌（即新牌）从底牌区移除
    state->getBottomPile().removeCardById(newCardId_);

    // 2. 把新牌放回来源牌堆
    PileData* sourcePile = nullptr;
    switch (sourcePile_) {
        case PileData::Type::MAIN:   sourcePile = nullptr; break;  // 3列模式下不用
        case PileData::Type::BOTTOM: sourcePile = &state->getBottomPile(); break;
        case PileData::Type::SPARE:  sourcePile = &state->getSparePile(); break;
    }
    if (!sourcePile) return false;

    // 从来源牌堆移除之前放回的原底牌
    if (oldBottomCardId_ >= 0) {
        sourcePile->removeCardById(oldBottomCardId_);
    }

    // 把新牌放回来源堆
    newCardData_.removed = false;
    newCardData_.faceUp = true;
    sourcePile->addCard(newCardData_);

    // 3. 恢复旧底牌
    if (oldBottomCardId_ >= 0) {
        oldBottomCardData_.faceUp = true;
        state->setBottomCard(oldBottomCardData_);
    } else {
        state->getBottomPile().clear();
    }

    return true;
}

std::string ReplaceBottomAction::getDescription() const {
    return "ReplaceBottom: card#" + std::to_string(newCardId_)
        + " replaces card#" + std::to_string(oldBottomCardId_);
}
