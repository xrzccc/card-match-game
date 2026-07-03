#include "MatchRule.h"
#include <algorithm>

bool MatchRule::canMatch(const CardData& cardA, const CardData& cardB) const {
    if (!cardA.isValid() || !cardB.isValid()) return false;
    int diff = getCircularDiff(cardA.value, cardB.value);
    return diff == 1;
}

bool MatchRule::canMatchWithBottom(const CardData& boardCard, int bottomValue) const {
    if (!boardCard.isValid() || bottomValue <= 0) return false;
    int diff = getCircularDiff(boardCard.value, bottomValue);
    return diff == 1;
}

int MatchRule::getCircularDiff(int value1, int value2) {
    if (value1 < 1 || value1 > 13 || value2 < 1 || value2 > 13) return -1;

    int diff = std::abs(value1 - value2);

    // K(13) 和 A(1) 视为差 1（循环）
    if (diff == 12) diff = 1;

    return diff;
}
