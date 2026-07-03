#pragma once

#include "Model/CardData.h"

/**
 * MatchRule — 匹配规则
 *
 * 判断两张牌是否可以匹配。
 *
 * 当前规则：点数差 ±1（Ace 和 King 循环，即 1 和 13 差 1）。
 * 无花色限制。
 *
 * 未来扩展：派生新类实现新规则（如同花色连锁、倍数匹配等）。
 */
class MatchRule {
public:
    virtual ~MatchRule() = default;

    /**
     * 判断 cardA 是否可以和 cardB 匹配
     * @return true 如果可以匹配
     */
    virtual bool canMatch(const CardData& cardA, const CardData& cardB) const;

    /**
     * 判断一张牌是否与底牌匹配（便捷方法）
     */
    bool canMatchWithBottom(const CardData& boardCard, int bottomValue) const;

    /**
     * 计算两点数之间的差（考虑 K-A 循环）
     * @return 最小差值（1 或 2 等，0 表示相同）
     */
    static int getCircularDiff(int value1, int value2);

    /**
     * 获取规则描述
     */
    virtual std::string getRuleDescription() const {
        return "Match: value difference of ±1 (including K↔A wrapping)";
    }
};
