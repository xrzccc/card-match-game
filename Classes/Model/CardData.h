#pragma once

#include <string>
#include <vector>
#include "cocos2d.h"

/** 卡牌类型（影响行为和渲染） */
enum class CardType {
    NORMAL = 0,
    WILD   = 1,   // 万能牌：匹配任何底牌
    BOMB   = 2,   // 炸弹：消除时炸掉相邻牌
    LOCK   = 3,   // 锁牌：需要消除相邻牌才能解锁
    FREEZE = 4    // 冰冻：翻开后锁定 N 步
};

/**
 * CardData — 卡牌数据模型
 *
 * 不依赖游戏逻辑，只管数据。支持：
 *   - 固定位置（关卡配置指定 x/y）
 *   - 覆盖关系（coveredBy/covers）
 *   - 卡牌类型（效果组件）
 */
struct CardData {
    int id = -1;
    int value = 0;          // 1-13
    int suit = 0;           // 0=S 1=H 2=C 3=D
    CardType type = CardType::NORMAL;
    bool faceUp = false;
    bool removed = false;

    // 位置（由关卡配置指定，View 直接读取）
    cocos2d::Vec2 position = cocos2d::Vec2::ZERO;

    // 覆盖关系（id 列表）
    std::vector<int> coveredBy;   // 被哪些牌压住
    std::vector<int> covers;       // 压住了哪些牌

    CardData() = default;
    CardData(int id_, int value_, int suit_, bool faceUp_ = false)
        : id(id_), value(value_), suit(suit_), faceUp(faceUp_) {}

    /** 没有被压 = 可点击 */
    bool isClickable() const {
        return faceUp && !removed && coveredBy.empty();
    }

    /** 从 coveredBy 中移除指定牌（压住它的牌被消除了） */
    void removeCoverBy(int cardId) {
        auto it = std::find(coveredBy.begin(), coveredBy.end(), cardId);
        if (it != coveredBy.end()) coveredBy.erase(it);
    }

    /** 花色符号 */
    std::string suitSymbol() const {
        static const char* syms[] = {"S","H","C","D"};
        return (suit >=0 && suit <=3) ? syms[suit] : "?";
    }

    /** 点数字符串 */
    std::string valueString() const {
        static const char* names[] = {
            "?","A","2","3","4","5","6","7","8","9","10","J","Q","K"
        };
        return (value >=1 && value <=13) ? names[value] : "?";
    }

    std::string displayName() const { return suitSymbol() + valueString(); }
    bool isValid() const { return id >= 0 && value >= 1 && value <= 13; }
};
