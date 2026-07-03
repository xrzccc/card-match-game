#include "ActionManager.h"
#include <algorithm>

ActionManager::~ActionManager() {
    clear();
}

bool ActionManager::execute(CardAction* action, GameState* state) {
    if (!action || !state) {
        delete action;
        return false;
    }

    if (!action->execute(state)) {
        delete action;
        return false;
    }

    history_.push_back(action);
    trimHistory();

    if (onActionExecuted_) {
        onActionExecuted_(action);
    }

    return true;
}

bool ActionManager::undo(GameState* state) {
    if (history_.empty() || !state) return false;

    CardAction* action = history_.back();
    history_.pop_back();

    bool success = action->undo(state);

    if (onActionUndone_) {
        onActionUndone_(action);
    }

    delete action;
    return success;
}

int ActionManager::undoMultiple(GameState* state, int steps) {
    int count = 0;
    for (int i = 0; i < steps; ++i) {
        if (!undo(state)) break;
        ++count;
    }
    return count;
}

void ActionManager::clear() {
    for (auto* action : history_) {
        delete action;
    }
    history_.clear();
}

void ActionManager::trimHistory() {
    while (history_.size() > maxHistory_) {
        delete history_.front();
        history_.erase(history_.begin());
    }
}
