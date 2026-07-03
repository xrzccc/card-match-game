#pragma once

#include <functional>
#include <vector>
#include <map>
#include "CardData.h"
#include "PileData.h"

/**
 * GameState — 游戏全局状态（数据驱动版）
 *
 * 主牌区：cards_ 扁平集合，每张卡自带 position 和 coveredBy/covers
 *         不再预设列数或布局，完全由关卡配置决定
 * 底牌区：bottomPile_（始终 1 张）
 * 备用堆：sparePile_（只出不进）
 */
class GameState {
public:
    using StateCallback = std::function<void()>;

    GameState() {
        auto forward = [this]() {
            if (onStateChanged_) onStateChanged_();
        };
        bottomPile_ = PileData(PileData::Type::BOTTOM);
        bottomPile_.setChangeCallback(forward);
        sparePile_  = PileData(PileData::Type::SPARE);
        sparePile_.setChangeCallback(forward);
    }

    // ── 主牌区（扁平集合） ──

    /** 获取所有未移除的卡牌 */
    std::vector<CardData*> getActiveCards() {
        std::vector<CardData*> result;
        for (auto& kv : cards_) {
            if (!kv.second.removed) result.push_back(&kv.second);
        }
        return result;
    }

    std::vector<const CardData*> getActiveCards() const {
        std::vector<const CardData*> result;
        for (auto& kv : cards_) {
            if (!kv.second.removed) result.push_back(&kv.second);
        }
        return result;
    }

    CardData* findCard(int cardId) {
        auto it = cards_.find(cardId);
        return (it != cards_.end()) ? &it->second : nullptr;
    }

    const CardData* findCard(int cardId) const {
        auto it = cards_.find(cardId);
        return (it != cards_.end()) ? &it->second : nullptr;
    }

    /** 添加卡牌到主牌区 */
    void addCard(const CardData& card) {
        cards_[card.id] = card;
    }

    /** 标记移除（不删数据，undo 时恢复） */
    void removeCard(int cardId) {
        auto it = cards_.find(cardId);
        if (it != cards_.end()) it->second.removed = true;
    }

    /** 恢复被移除的牌 */
    void restoreCard(int cardId) {
        auto it = cards_.find(cardId);
        if (it != cards_.end()) it->second.removed = false;
    }

    /** 更新覆盖关系：移除所有对被消牌的引用，若覆盖清空则翻开 */
    std::vector<int> updateCoverAfterRemove(int removedCardId) {
        std::vector<int> revealed;
        for (auto& kv : cards_) {
            auto& c = kv.second;
            if (c.removed) continue;
            auto it = std::find(c.coveredBy.begin(), c.coveredBy.end(), removedCardId);
            if (it != c.coveredBy.end()) {
                c.coveredBy.erase(it);
                if (c.coveredBy.empty()) {
                    c.faceUp = true;
                    revealed.push_back(c.id);
                }
            }
        }
        return revealed;
    }

    /** 可点击的卡牌（翻开 + 无覆盖 + 未移除） */
    std::vector<int> getClickableCardIds() const {
        std::vector<int> result;
        for (auto& kv : cards_) {
            if (kv.second.isClickable()) result.push_back(kv.first);
        }
        return result;
    }

    /** 主牌区总牌数 */
    size_t getTotalMainCards() const {
        size_t n = 0;
        for (auto& kv : cards_) if (!kv.second.removed) ++n;
        return n;
    }

    bool isMainEmpty() const { return getTotalMainCards() == 0; }

    // ── 底牌 ──
    PileData& getBottomPile() { return bottomPile_; }
    const PileData& getBottomPile() const { return bottomPile_; }
    const CardData* getCurrentBottomCard() const { return bottomPile_.getTopCard(); }
    int getCurrentBottomValue() const {
        auto* c = bottomPile_.getTopCard();
        return c ? c->value : -1;
    }
    void setBottomCard(const CardData& card) { bottomPile_.setTopCard(card); }

    // ── 备用堆 ──
    PileData& getSparePile() { return sparePile_; }
    const PileData& getSparePile() const { return sparePile_; }
    bool isSpareEmpty() const { return sparePile_.isEmpty(); }

    // ── 游戏状态 ──
    bool isGameOver() const { return isMainEmpty(); }
    bool isWin() const { return isGameOver(); }
    int allocateCardId() { return nextCardId_++; }
    void resetCardIdAllocator() { nextCardId_ = 0; }
    void setNextCardId(int id) { if (id > nextCardId_) nextCardId_ = id; }

    void reset() {
        cards_.clear();
        bottomPile_.clear();
        sparePile_.clear();
        nextCardId_ = 0;
    }

    void setStateChangedCallback(StateCallback cb) { onStateChanged_ = std::move(cb); }

private:
    std::map<int, CardData> cards_;    // cardId → CardData
    PileData bottomPile_{PileData::Type::BOTTOM};
    PileData sparePile_{PileData::Type::SPARE};
    int nextCardId_ = 0;
    StateCallback onStateChanged_;
};
