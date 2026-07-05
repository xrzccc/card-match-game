#include "LevelManager.h"
#include <algorithm>

void LevelManager::applyPyramidTemplate(LayoutConfig& config) {
    int rows = config.params.rows;
    float sx = config.params.startX;
    float sy = config.params.startY;
    float spaceX = config.params.spacingX;
    float spaceY = config.params.spacingY;

    config.cards.clear();
    int id = 0;
    for (int row = 0; row < rows; ++row) {
        int cardsInRow = row + 1;
        float rowWidth = cardsInRow * spaceX;
        float rowStartX = sx - rowWidth / 2.0f + spaceX / 2.0f;
        for (int col = 0; col < cardsInRow; ++col) {
            CardConfig c;
            c.id = id++;
            c.x = rowStartX + col * spaceX;
            c.y = sy - row * spaceY;
            // 被下面一行压住（下层压上层）
            if (row < rows - 1) {
                c.coveredBy.push_back((row+1)*(row+2)/2 + col);
                c.coveredBy.push_back((row+1)*(row+2)/2 + (col+1));
            }
            // 压住上面一行
            if (row > 0) {
                if (col > 0) c.covers.push_back((row-1)*row/2 + (col-1));
                if (col < row) c.covers.push_back((row-1)*row/2 + col);
            }
            c.faceUp = c.coveredBy.empty();
            config.cards.push_back(c);
        }
    }
    config.totalCards = id;
}

void LevelManager::applyColumnTemplate(LayoutConfig& config, int numColumns) {
    float startY = config.params.startY;
    float spaceY = config.params.spacingY;
    float colCenters[3] = { 220.0f, 540.0f, 860.0f };

    int perCol = config.totalCards / numColumns;
    int rem = config.totalCards % numColumns;

    config.cards.clear();
    int id = 0;
    for (int col = 0; col < numColumns; ++col) {
        int count = perCol + (col < rem ? 1 : 0);
        for (int row = 0; row < count; ++row) {
            CardConfig c;
            c.id = id++;
            c.x = colCenters[col];
            c.y = startY - row * spaceY;
            if (row < count - 1) c.coveredBy.push_back(c.id + 1);  // 被下面一张压住
            if (row > 0) c.covers.push_back(c.id - 1);              // 压住上面一张
            c.faceUp = c.coveredBy.empty();
            config.cards.push_back(c);
        }
    }
}

void LevelManager::applyInvertedPyramidTemplate(LayoutConfig& config, int count) {
    int rows = config.params.rows;
    float startY = config.params.startY;
    float spaceY = config.params.spacingY;
    float gapX = 150.0f;  // 同行卡牌中心距
    // 金字塔中心均匀分布
    std::vector<float> centers;
    float totalW = (rows - 1) * gapX;  // 单个金字塔宽度
    float margin = (1080.0f - count * totalW) / (count + 1);
    for (int p = 0; p < count; ++p)
        centers.push_back(margin + totalW / 2.0f + p * (totalW + margin));

    config.cards.clear();
    int id = 0;

    // 每个倒金字塔 = rows*(rows+1)/2 张，先记录每张属于哪个金字塔和行列
    struct Slot { int pyr, row, col; };
    std::vector<Slot> slots;
    for (int p = 0; p < count; ++p)
        for (int row = 0; row < rows; ++row)
            for (int col = 0; col < rows - row; ++col)
                slots.push_back({p, row, col});

    // 生成卡牌
    for (auto& s : slots) {
        int cardsInRow = rows - s.row;
        float rowW = (cardsInRow - 1) * gapX;
        CardConfig c;
        c.id = id++;
        c.x = centers[s.pyr] - rowW / 2.0f + s.col * gapX;
        c.y = startY - s.row * spaceY;
        c.faceUp = (s.row == rows - 1);  // 只有最后一行（尖端）翻开
        config.cards.push_back(c);
    }
    config.totalCards = id;

    // 精确覆盖关系：row 的第 col 张被 row+1 的第 col-1 和 col 张压住
    for (size_t i = 0; i < slots.size(); ++i) {
        auto& me = slots[i];
        if (me.row == rows - 1) continue;  // 最底行不被压
        // 找下一行的卡牌
        for (size_t j = 0; j < slots.size(); ++j) {
            auto& other = slots[j];
            if (other.pyr != me.pyr) continue;
            if (other.row != me.row + 1) continue;
            if (other.col == me.col || other.col == me.col - 1) {
                config.cards[i].coveredBy.push_back(config.cards[j].id);
            }
        }
    }
    // covers 反向
    for (size_t i = 0; i < config.cards.size(); ++i) {
        for (int cb : config.cards[i].coveredBy) {
            config.cards[cb].covers.push_back(config.cards[i].id);
        }
    }
}

void LevelManager::applyStackedInvertedTemplate(LayoutConfig& config) {
    int rows = config.params.rows;
    float topY = config.params.startY;
    float gap = config.params.spacingY;  // 两塔间距
    float rowSpace = 50.0f;
    float gapX = 150.0f;

    config.cards.clear();
    int id = 0;

    // 两个金字塔，上下排列
    float startY[2];
    startY[0] = topY;
    startY[1] = topY - (rows * rowSpace) - gap;

    for (int pyr = 0; pyr < 2; ++pyr) {
        float sy = startY[pyr];
        float cx = 540.0f;  // 居中

        struct Slot { int row, col; };
        std::vector<Slot> slots;
        for (int row = 0; row < rows; ++row)
            for (int col = 0; col < rows - row; ++col)
                slots.push_back({row, col});

        int baseId = id;
        for (auto& s : slots) {
            int cardsInRow = rows - s.row;
            float rowW = (cardsInRow - 1) * gapX;
            CardConfig c;
            c.id = id++;
            c.x = cx - rowW / 2.0f + s.col * gapX;
            c.y = sy - s.row * rowSpace;
            c.faceUp = (s.row == rows - 1);
            config.cards.push_back(c);
        }

        // 覆盖关系
        for (size_t i = 0; i < slots.size(); ++i) {
            auto& me = slots[i];
            if (me.row == rows - 1) continue;
            for (size_t j = 0; j < slots.size(); ++j) {
                auto& o = slots[j];
                if (o.row != me.row + 1) continue;
                if (o.col == me.col || o.col == me.col - 1)
                    config.cards[baseId + i].coveredBy.push_back(config.cards[baseId + j].id);
            }
        }
        for (size_t i = 0; i < slots.size(); ++i)
            for (int cb : config.cards[baseId + i].coveredBy)
                config.cards[cb].covers.push_back(config.cards[baseId + i].id);
    }
    config.totalCards = id;
}

std::vector<CardData> LevelManager::generateCards(const LayoutConfig& config) {
    LayoutConfig cfg = config;

    if (!cfg.templateName.empty()) {
        if (cfg.templateName == "pyramid") applyPyramidTemplate(cfg);
        else if (cfg.templateName == "columns") applyColumnTemplate(cfg, 3);
        else if (cfg.templateName == "inverted_pyramid") applyInvertedPyramidTemplate(cfg, 2);
        else if (cfg.templateName == "stacked_inverted") applyStackedInvertedTemplate(cfg);
    }

    // 如果没指定点数，随机生成
    bool hasValues = false;
    for (auto& c : cfg.cards) { if (c.value > 1) { hasValues = true; break; } }

    if (!hasValues) {
        std::vector<int> deck;
        for (int s = 0; s < 4; ++s)
            for (int v = 1; v <= 13; ++v)
                deck.push_back(v);
        for (size_t i = 0; i < deck.size(); ++i) {
            size_t j = i + (rand() % (deck.size() - i));
            std::swap(deck[i], deck[j]);
        }
        int di = 0;
        for (auto& c : cfg.cards) {
            if (di < (int)deck.size()) c.value = deck[di++];
            c.suit = (c.suit > 0) ? c.suit : (rand() % 4);
        }
    }

    std::vector<CardData> result;
    for (auto& cc : cfg.cards) {
        CardData cd;
        cd.id = cc.id;
        cd.value = cc.value;
        cd.suit = cc.suit;
        cd.faceUp = cc.faceUp;
        cd.position = cocos2d::Vec2(cc.x, cc.y);
        cd.coveredBy = cc.coveredBy;
        cd.covers = cc.covers;
        if (cc.type == "wild") cd.type = CardType::WILD;
        if (cc.type == "bomb") cd.type = CardType::BOMB;
        if (cc.type == "lock") cd.type = CardType::LOCK;
        result.push_back(cd);
    }
    return result;
}
