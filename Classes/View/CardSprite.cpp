#include "CardSprite.h"

USING_NS_CC;

const float CardSprite::CARD_WIDTH  = 140.0f;
const float CardSprite::CARD_HEIGHT = 200.0f;

// ── 资源路径辅助 ──

std::string CardSprite::getColorStr(int suit) {
    return (suit == 0 || suit == 2) ? "black" : "red";
}

std::string CardSprite::getValueStr(int value) {
    switch (value) {
        case 1:  return "A";
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        default: return std::to_string(value);
    }
}

std::string CardSprite::getSuitFileName(int suit) {
    switch (suit) {
        case 0: return "spade.png";
        case 1: return "heart.png";
        case 2: return "club.png";
        case 3: return "diamond.png";
        default: return "spade.png";
    }
}

// ═══════════════════════════════════════════════════════════

CardSprite* CardSprite::create(const CardData& cardData) {
    auto* sprite = new (std::nothrow) CardSprite();
    if (sprite && sprite->init(cardData)) {
        sprite->autorelease();
        return sprite;
    }
    CC_SAFE_DELETE(sprite);
    return nullptr;
}

bool CardSprite::init(const CardData& cardData) {
    if (!Node::init()) return false;

    cardData_ = cardData;
    cardId_ = cardData.id;
    setContentSize(Size(CARD_WIDTH, CARD_HEIGHT));
    setAnchorPoint(Vec2(0.5f, 0.5f));

    buildDisplay();
    setupTouchListener();
    return true;
}

// ═══════════════════════════════════════════════════════════
// 构建显示
// ═══════════════════════════════════════════════════════════

void CardSprite::buildDisplay() {
    if (cardData_.faceUp) {
        buildFaceUp();
    } else {
        buildFaceDown();
    }
}

void CardSprite::buildFaceUp() {
    float w = CARD_WIDTH;
    float h = CARD_HEIGHT;

    // 1. 基底
    baseSprite_ = Sprite::create("res/card_general.png");
    if (baseSprite_) {
        baseSprite_->setPosition(Vec2(w / 2, h / 2));
        float sx = w / baseSprite_->getContentSize().width;
        float sy = h / baseSprite_->getContentSize().height;
        baseSprite_->setScale(sx, sy);
        addChild(baseSprite_, 0);
    }

    std::string colorStr = getColorStr(cardData_.suit);
    std::string valueStr = getValueStr(cardData_.value);
    std::string suitPath = "res/suits/" + getSuitFileName(cardData_.suit);

    // 2. 中央偏下 — 大数字
    std::string bigPath = "res/number/big_" + colorStr + "_" + valueStr + ".png";
    numberSprite_ = Sprite::create(bigPath);
    if (numberSprite_) {
        numberSprite_->setPosition(Vec2(w / 2, h / 2 - 30));
        numberSprite_->setScale(0.55f);
        addChild(numberSprite_, 1);
    }

    // 3. 左上角 — 小数字（留间距）
    std::string smallPath = "res/number/small_" + colorStr + "_" + valueStr + ".png";
    auto* smallNum = Sprite::create(smallPath);
    if (smallNum) {
        smallNum->setAnchorPoint(Vec2(0, 1));
        smallNum->setPosition(Vec2(14, h - 12));
        smallNum->setScale(0.7f);
        addChild(smallNum, 1);
    }

    // 4. 右上角 — 花色（留间距）
    auto* rightSuit = Sprite::create(suitPath);
    if (rightSuit) {
        rightSuit->setAnchorPoint(Vec2(1, 1));
        rightSuit->setPosition(Vec2(w - 14, h - 12));
        rightSuit->setScale(0.45f);
        addChild(rightSuit, 1);
    }
}

void CardSprite::buildFaceDown() {
    float w = CARD_WIDTH;
    float h = CARD_HEIGHT;

    // 背面：card_general.png 加暗色遮罩
    baseSprite_ = Sprite::create("res/card_general.png");
    if (baseSprite_) {
        baseSprite_->setPosition(Vec2(w / 2, h / 2));
        float sx = w / baseSprite_->getContentSize().width;
        float sy = h / baseSprite_->getContentSize().height;
        baseSprite_->setScale(sx, sy);
        baseSprite_->setColor(Color3B(70, 80, 110));  // 蓝灰色调表示背面
        addChild(baseSprite_, 0);
    }
}

// ═══════════════════════════════════════════════════════════
// 公共接口
// ═══════════════════════════════════════════════════════════

void CardSprite::setFaceUp(bool faceUp) {
    if (cardData_.faceUp == faceUp) return;
    cardData_.faceUp = faceUp;

    // 清除旧子节点重建
    removeAllChildrenWithCleanup(true);
    baseSprite_ = nullptr;
    numberSprite_ = nullptr;

    buildDisplay();
}

void CardSprite::setHighlight(bool highlight) {
    if (highlight) {
        setScale(1.08f);
        setColor(Color3B(220, 255, 220));
    } else {
        setScale(1.0f);
        setColor(Color3B::WHITE);
    }
}

void CardSprite::setInteractive(bool interactive) {
    interactive_ = interactive;
}

// ── 动画 ──

void CardSprite::animateMoveTo(const Vec2& targetPos, float duration) {
    stopAllActions();
    runAction(MoveTo::create(duration, targetPos));
}

void CardSprite::animateMoveTo(const Vec2& targetPos,
                                std::function<void()> onComplete,
                                float duration) {
    stopAllActions();
    auto* move = MoveTo::create(duration, targetPos);
    if (onComplete) {
        runAction(Sequence::create(move, CallFunc::create(onComplete), nullptr));
    } else {
        runAction(move);
    }
}

// ═══════════════════════════════════════════════════════════
// 触摸事件
// ═══════════════════════════════════════════════════════════

void CardSprite::setupTouchListener() {
    auto* listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* t, Event*) {
        return onTouchBegan(t, nullptr);
    };
    listener->onTouchEnded = [this](Touch* t, Event*) {
        onTouchEnded(t, nullptr);
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

bool CardSprite::onTouchBegan(Touch* touch, Event*) {
    if (!interactive_ || !isVisible()) return false;
    Vec2 lp = convertToNodeSpace(touch->getLocation());
    if (Rect(0, 0, CARD_WIDTH, CARD_HEIGHT).containsPoint(lp)) {
        setScale(0.95f);
        return true;
    }
    return false;
}

void CardSprite::onTouchEnded(Touch* touch, Event*) {
    setScale(1.0f);
    Vec2 lp = convertToNodeSpace(touch->getLocation());
    if (Rect(0, 0, CARD_WIDTH, CARD_HEIGHT).containsPoint(lp) && onTouched_) {
        onTouched_(cardId_);
    }
}
