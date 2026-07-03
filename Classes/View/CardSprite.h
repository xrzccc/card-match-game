#pragma once

#include "cocos2d.h"
#include "Model/CardData.h"

/**
 * CardSprite — 单张卡牌视觉节点
 *
 * 每张牌由 3 层图片叠加而成：
 *   1. card_general.png   — 卡牌基底（底板）
 *   2. big_{color}_{value}.png — 中央数字
 *   3. {suit}.png          — 中央花色
 *
 * 花色→颜色映射：♠(0)=black, ♥(1)=red, ♣(2)=black, ♦(3)=red
 */
class CardSprite : public cocos2d::Node {
public:
    static const float CARD_WIDTH;
    static const float CARD_HEIGHT;

    using TouchCallback = std::function<void(int cardId)>;

    static CardSprite* create(const CardData& cardData);

    bool init(const CardData& cardData);

    int getCardId() const { return cardId_; }
    const CardData& getCardData() const { return cardData_; }

    void setFaceUp(bool faceUp);
    bool isFaceUp() const { return cardData_.faceUp; }

    void setHighlight(bool highlight);
    void setInteractive(bool interactive);

    // 动画
    void animateMoveTo(const cocos2d::Vec2& targetPos, float duration = 0.25f);
    void animateMoveTo(const cocos2d::Vec2& targetPos,
                       std::function<void()> onComplete, float duration = 0.25f);

    void setOnTouched(TouchCallback cb) { onTouched_ = std::move(cb); }

private:
    int cardId_ = -1;
    CardData cardData_;
    bool interactive_ = true;
    TouchCallback onTouched_;

    // Sprite 层
    cocos2d::Sprite* baseSprite_ = nullptr;    // 卡牌基底
    cocos2d::Sprite* numberSprite_ = nullptr;  // 中央大数字

    void buildDisplay();
    void buildFaceUp();
    void buildFaceDown();

    static std::string getColorStr(int suit);
    static std::string getValueStr(int value);
    static std::string getSuitFileName(int suit);

    // 触摸
    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);
    void onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event);
    void setupTouchListener();
};
