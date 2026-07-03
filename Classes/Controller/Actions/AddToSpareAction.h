#pragma once

#include "CardAction.h"
#include "Model/CardData.h"

class AddToSpareAction : public CardAction {
public:
    AddToSpareAction();

    bool execute(GameState* state) override;
    bool undo(GameState* state) override;

    std::string getDescription() const override;
    Type getType() const override { return Type::CUSTOM; }

private:
    int addedCardId_ = -1;
    CardData addedCardData_;
};
