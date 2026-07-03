#include "AddToSpareAction.h"
#include <cstdlib>

AddToSpareAction::AddToSpareAction() {}

bool AddToSpareAction::execute(GameState* state) {
    if (!state) return false;

    // 随机生成一张牌
    CardData card;
    card.id = state->allocateCardId();
    card.value = (rand() % 13) + 1;     // 1-13
    card.suit = rand() % 4;              // 0-3
    card.faceUp = false;
    card.type = CardType::NORMAL;

    addedCardId_ = card.id;
    addedCardData_ = card;

    // 加到备用堆底部（索引0），不影响当前抽牌顺序
    state->getSparePile().addCardAt(card, 0);

    return true;
}

bool AddToSpareAction::undo(GameState* state) {
    if (!state) return false;
    state->getSparePile().removeCardById(addedCardId_);
    return true;
}

std::string AddToSpareAction::getDescription() const {
    return "AddToSpare: card#" + std::to_string(addedCardId_);
}
