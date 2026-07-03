#pragma once

#include <vector>
#include <functional>
#include "CardData.h"

class PileData {
public:
    enum class Type { MAIN, BOTTOM, SPARE };
    using ChangeCallback = std::function<void()>;

    explicit PileData(Type type) : type_(type) {}
    PileData() : type_(Type::MAIN) {}

    Type getType() const { return type_; }
    size_t size() const { return cards_.size(); }
    bool isEmpty() const { return cards_.empty(); }

    const CardData& getCard(int index) const { return cards_[index]; }
    CardData& getCard(int index) { return cards_[index]; }
    const std::vector<CardData>& getAllCards() const { return cards_; }
    std::vector<CardData>& getAllCards() { return cards_; }

    const CardData* findCardById(int id) const {
        for (auto& c : cards_) if (c.id == id) return &c;
        return nullptr;
    }
    int findIndexById(int id) const {
        for (size_t i = 0; i < cards_.size(); ++i)
            if (cards_[i].id == id) return (int)i;
        return -1;
    }

    void addCard(const CardData& card) { cards_.push_back(card); notifyChange(); }
    void addCardAt(const CardData& card, int index) {
        cards_.insert(cards_.begin() + index, card); notifyChange();
    }
    CardData removeCardById(int id) {
        for (auto it = cards_.begin(); it != cards_.end(); ++it) {
            if (it->id == id) { CardData r = *it; cards_.erase(it); notifyChange(); return r; }
        }
        return CardData();
    }
    CardData removeTop() {
        if (cards_.empty()) return CardData();
        CardData t = cards_.back(); cards_.pop_back(); notifyChange(); return t;
    }
    void flipCardUp(int index) {
        if (index >= 0 && index < (int)cards_.size()) { cards_[index].faceUp = true; notifyChange(); }
    }
    std::vector<CardData> getFaceUpCards() const {
        std::vector<CardData> r;
        for (auto& c : cards_) if (c.faceUp && !c.removed) r.push_back(c);
        return r;
    }
    const CardData* getTopCard() const { return cards_.empty() ? nullptr : &cards_.back(); }
    void setTopCard(const CardData& card) {
        if (cards_.empty()) cards_.push_back(card);
        else cards_.back() = card;
        notifyChange();
    }
    void clear() { cards_.clear(); notifyChange(); }
    void setChangeCallback(ChangeCallback cb) { onChange_ = std::move(cb); }

private:
    Type type_;
    std::vector<CardData> cards_;
    ChangeCallback onChange_;
    void notifyChange() { if (onChange_) onChange_(); }
};
