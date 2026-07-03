#include "PileView.h"

USING_NS_CC;

PileView* PileView::create(LayoutMode mode) {
    auto* view = new (std::nothrow) PileView();
    if (view && view->init(mode)) {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool PileView::init(LayoutMode mode) {
    if (!Node::init()) return false;
    mode_ = mode;
    return true;
}

void PileView::rebuildBoard(const GameState& state) {
    for (auto& p : cardSprites_) { p.second->removeFromParent(); }
    cardSprites_.clear();
    layoutBoard(state);
}

void PileView::rebuildFromData(const PileData& pileData) {
    for (auto& p : cardSprites_) { p.second->removeFromParent(); }
    cardSprites_.clear();
    switch (mode_) {
        case LayoutMode::SINGLE: layoutSingle(pileData); break;
        case LayoutMode::STACK:  layoutStack(pileData);  break;
        default: break;
    }
}

CardSprite* PileView::getCardSprite(int cardId) const {
    auto it = cardSprites_.find(cardId);
    return (it != cardSprites_.end()) ? it->second : nullptr;
}

Vec2 PileView::getCardPosition(int cardId) const {
    auto it = cardSprites_.find(cardId);
    return (it != cardSprites_.end()) ? it->second->getPosition() : Vec2::ZERO;
}

// ═══════════════════════════════════════════════════════════
// 数据驱动布局 — 每张牌按 CardData.position 放置
// ═══════════════════════════════════════════════════════════

void PileView::layoutBoard(const GameState& state) {
    for (auto& kv : state.getActiveCards()) {
        const CardData& card = *kv;
        if (card.removed) continue;

        auto* sprite = CardSprite::create(card);
        if (!sprite) continue;

        sprite->setPosition(card.position);
        sprite->setInteractive(card.isClickable());

        sprite->setOnTouched([this](int cid) {
            onCardTouchedHandler(cid);
        });

        addChild(sprite);
        cardSprites_[card.id] = sprite;
    }
}

// ═══════════════════════════════════════════════════════════
// 单张（底牌区）
// ═══════════════════════════════════════════════════════════

void PileView::layoutSingle(const PileData& pileData) {
    const auto& cards = pileData.getAllCards();
    if (cards.empty()) return;

    const CardData& card = cards.back();
    auto* sprite = CardSprite::create(card);
    if (sprite) {
        sprite->setPosition(Vec2(200, 200));
        sprite->setInteractive(false);
        addChild(sprite);
        cardSprites_[card.id] = sprite;
    }
}

// ═══════════════════════════════════════════════════════════
// 堆叠（备用牌堆）
// ═══════════════════════════════════════════════════════════

void PileView::layoutStack(const PileData& pileData) {
    const auto& cards = pileData.getAllCards();
    int total = static_cast<int>(cards.size());
    if (total == 0) return;

    int show = std::min(total, 5);
    for (int i = total - show; i < total; ++i) {
        auto* sprite = CardSprite::create(cards[i]);
        if (sprite) {
            float off = static_cast<float>(i - (total - show)) * 3.0f;
            sprite->setPosition(Vec2(100 + off, 200 + off));
            sprite->setFaceUp(false);
            sprite->setInteractive(false);
            addChild(sprite);
            cardSprites_[cards[i].id] = sprite;
        }
    }
}

// ═══════════════════════════════════════════════════════════
// 动画 & 触摸
// ═══════════════════════════════════════════════════════════

void PileView::animateCardTo(int cardId, const Vec2& targetPos, float duration) {
    auto it = cardSprites_.find(cardId);
    if (it != cardSprites_.end()) it->second->animateMoveTo(targetPos, duration);
}

void PileView::animateCardTo(int cardId, const Vec2& targetPos,
                              std::function<void()> onComplete, float duration) {
    auto it = cardSprites_.find(cardId);
    if (it != cardSprites_.end()) it->second->animateMoveTo(targetPos, onComplete, duration);
}

void PileView::onCardTouchedHandler(int cardId) {
    if (onCardTouched_) onCardTouched_(cardId);
}
