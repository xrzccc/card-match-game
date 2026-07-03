#include "GameController.h"
#include "LevelManager.h"
#include "Actions/MatchCardAction.h"
#include "Actions/DrawCardAction.h"
#include "Actions/AddToSpareAction.h"
#include <algorithm>
#include <random>
#include <chrono>

GameController::GameController() {
    actionManager_.setOnActionExecuted([this](CardAction* action) {
        checkGameOver();
        if (onActionExecuted_) onActionExecuted_(action);
    });
    actionManager_.setOnActionUndone([this](CardAction* action) {
        checkGameOver();
        if (onActionUndone_) onActionUndone_(action);
    });
}

GameController::~GameController() {}

// ═══════════════════════════════════════════════════════════
// 加载关卡
// ═══════════════════════════════════════════════════════════

void GameController::loadLevel(const LevelGameplay& gameplay, const LayoutConfig& layout) {
    state_.reset();
    actionManager_.clear();

    // 生成卡牌
    auto cards = LevelManager().generateCards(layout);

    int maxId = 0;
    for (auto& c : cards) {
        if (c.id > maxId) maxId = c.id;
        state_.addCard(c);
    }
    state_.setNextCardId(maxId + 1);

    // 备用堆
    auto deck = createShuffledDeck();
    int spareNeeded = std::min(gameplay.deckCount, (int)deck.size());
    auto rng = std::default_random_engine(
        (unsigned)std::chrono::system_clock::now().time_since_epoch().count());
    std::shuffle(deck.begin(), deck.end(), rng);
    for (int i = 0; i < spareNeeded; ++i) {
        deck[i].faceUp = false;
        state_.getSparePile().addCard(deck[i]);
    }

    // 初始底牌
    if (!state_.isSpareEmpty()) {
        CardData initial = state_.getSparePile().removeTop();
        initial.faceUp = true;
        state_.setBottomCard(initial);
    }

    notifyStateChanged();
}

void GameController::newGame(int cardCount) {
    LayoutConfig layout;
    layout.templateName = "columns";
    layout.totalCards = cardCount;
    layout.params.startY = 1280.0f;
    layout.params.spacingY = 40.0f;

    LevelGameplay gp;
    gp.deckCount = 52 - cardCount;
    gp.enableUndo = true;
    loadLevel(gp, layout);
}

// ═══════════════════════════════════════════════════════════

std::vector<CardData> GameController::createShuffledDeck() {
    std::vector<CardData> deck;
    deck.reserve(52);
    for (int suit = 0; suit < 4; ++suit) {
        for (int value = 1; value <= 13; ++value) {
            deck.emplace_back(state_.allocateCardId(), value, suit, false);
        }
    }
    return deck;
}

// ═══════════════════════════════════════════════════════════
// 翻开状态
// ═══════════════════════════════════════════════════════════

void GameController::updateFaceUpState() {
    // 数据驱动：faceUp 由覆盖关系决定，这里确保一致性
    for (auto& kv : state_.getActiveCards()) {
        kv->faceUp = kv->coveredBy.empty();
    }
}

// ═══════════════════════════════════════════════════════════
// 用户操作
// ═══════════════════════════════════════════════════════════

bool GameController::onBoardCardClicked(int cardId, const cocos2d::Vec2& position) {
    const CardData* card = state_.findCard(cardId);
    if (!card || !card->isClickable()) return false;

    int bottomValue = state_.getCurrentBottomValue();
    if (card->type != CardType::WILD) {
        if (!matchRule_.canMatchWithBottom(*card, bottomValue)) return false;
    }

    // 连击加分
    incCombo();
    int points = 100 * comboCount_;
    addScore(points);

    auto* action = new MatchCardAction(cardId, position, comboCount_, points);
    return actionManager_.execute(action, &state_);
}

bool GameController::onDrawFromSpare() {
    if (state_.isSpareEmpty()) return false;
    resetCombo();  // 抽牌断连
    auto* action = new DrawCardAction();
    return actionManager_.execute(action, &state_);
}

bool GameController::onAddToSpare() {
    addScore(-50);  // +Card 扣分
    auto* action = new AddToSpareAction();
    return actionManager_.execute(action, &state_);
}

bool GameController::onUndo() {
    // 检查栈顶 Action 类型，恢复分数/combo
    auto* top = actionManager_.peekTopAction();
    if (top) {
        if (top->getType() == CardAction::Type::MATCH_CARD) {
            auto* ma = static_cast<MatchCardAction*>(top);
            addScore(-ma->getScoreAdded());
            setCombo(ma->getComboBefore());
        } else if (top->getType() == CardAction::Type::CUSTOM) {
            addScore(50);  // 撤销 +Card，加回 50 分
        } else if (top->getType() == CardAction::Type::DRAW_CARD) {
            // Draw undo 不恢复combo（抽牌已断连，undo应恢复连击...
            // 简单处理：先不恢复，后续可优化
        }
    }
    return actionManager_.undo(&state_);
}

// ═══════════════════════════════════════════════════════════
// 查询
// ═══════════════════════════════════════════════════════════

bool GameController::canMatchCard(int cardId) const {
    const CardData* card = state_.findCard(cardId);
    if (!card || !card->isClickable()) return false;
    if (card->type == CardType::WILD) return true;
    return matchRule_.canMatchWithBottom(*card, state_.getCurrentBottomValue());
}

std::vector<int> GameController::getMatchableCardIds() const {
    std::vector<int> result;
    for (auto& kv : state_.getActiveCards()) {
        const CardData* c = kv;
        if (!c->isClickable()) continue;
        if (c->type == CardType::WILD || matchRule_.canMatchWithBottom(*c, state_.getCurrentBottomValue())) {
            result.push_back(c->id);
        }
    }
    return result;
}

void GameController::notifyStateChanged() {
    if (onStateChanged_) onStateChanged_();
}

void GameController::checkGameOver() {
    if (state_.isGameOver() && onGameOver_) {
        onGameOver_(state_.isWin());
    }
}
