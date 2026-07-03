# 🧩 扩展指南

---

## 一、新增关卡（不改 C++）

**第 1 步：创建牌局 JSON**

`Resources/levels/level_004_xxx.json`：
```json
{
    "name": "My Level",
    "template": "pyramid",
    "totalCards": 28,
    "params": { "rows": 7, "startX": 540, "startY": 1280, "spacingX": 130, "spacingY": 55 }
}
```

可选模板：`columns`、`pyramid`、`inverted_pyramid`，或自定义 cards 列表。

覆盖规则统一：下层压上层，coveredBy 为空 = 翻开。

**第 2 步：索引加条目**

`Resources/levels/level_index.json`：
```json
{ "id": 4, "name": "My Level", "file": "levels/level_004_xxx.json",
  "enableUndo": true, "deckCount": 24,
  "stars": { "t1": 100, "t2": 200, "t3": 300 } }
```

LevelSelectScene 自动多一个按钮。

---

## 二、新增卡牌类型

### 2.1 加枚举

```cpp
// Model/CardData.h
enum class CardType { NORMAL=0, WILD=1, BOMB=2, LOCK=3, FREEZE=4 };
```

### 2.2 匹配规则

```cpp
// MatchRule.cpp — canMatchWithBottom()
if (card.type == CardType::WILD) return true;    // 万能牌跳过
if (card.type == CardType::LOCK) return false;   // 锁牌不能匹配
```

GameController 已预留：
```cpp
if (card->type != CardType::WILD) {
    if (!matchRule_.canMatchWithBottom(*card, bottomValue)) return false;
}
```

### 2.3 渲染

```cpp
// CardSprite.cpp buildFaceUp()
if (cardData_.type == CardType::WILD) {
    baseSprite_ = Sprite::create("res/wild_card.png");
    return;  // 不加载数字花色层
}
```

### 2.4 关卡 JSON 指定

```json
{ "id": 5, "value": 1, "type": "wild", "x": 500, "y": 1000 }
```

### 2.5 效果组件（进阶）

```cpp
struct CardEffect {
    virtual bool canBeClicked(const CardData&, const GameState&) { return true; }
    virtual void onMatched(CardData&, GameState&) {}
    virtual void onRevealed(CardData&, GameState&) {}
};
// CardData: std::vector<CardEffect*> effects;
```

新增效果 = 新增 Effect 子类，不改 MatchCardAction。

---

## 三、新增布局模板

### 3.1 LevelManager 加方法

```cpp
// LevelManager.h
void applyDiamondTemplate(LayoutConfig& config, int count);

// LevelManager.cpp — 生成 CardConfig 列表
void LevelManager::applyDiamondTemplate(LayoutConfig& config, int count) {
    // 计算 x, y, coveredBy, covers
    // 像 inverted_pyramid 一样用 Slot 辅助结构
}
```

### 3.2 注册

```cpp
// generateCards() 中
else if (cfg.templateName == "diamond") applyDiamondTemplate(cfg, 1);
```

### 3.3 关卡 JSON 使用

```json
{ "template": "diamond", "totalCards": 16, "params": { ... } }
```

---

## 四、新增回退类型

### 4.1 批量回退（已有）

```cpp
actionManager_.undoMultiple(&state_, 3);  // 一次回退 3 步
```

### 4.2 按类型过滤

```cpp
bool ActionManager::undoByType(GameState* s, CardAction::Type t) {
    for (auto it = history_.rbegin(); it != history_.rend(); ++it) {
        if ((*it)->getType() == t) {
            (*it)->undo(s);
            history_.erase(std::next(it).base());
            return true;
        }
    }
    return false;
}
```

### 4.3 宏指令 Action（多操作原子回退）

```cpp
class CompositeAction : public CardAction {
    std::vector<CardAction*> subs_;
    bool execute(GameState* s) override {
        for (auto* a : subs_) if (!a->execute(s)) return false;
        return true;
    }
    bool undo(GameState* s) override {
        for (auto it = subs_.rbegin(); it != subs_.rend(); ++it)
            if (!(*it)->undo(s)) return false;
        return true;
    }
};
```

### 4.4 新增独立操作类型

参考 `AddToSpareAction`，完整步骤：

1. `Actions/XxxAction.h/.cpp` — 继承 CardAction，实现 execute() + undo()
2. `GameController.h/.cpp` — 加 `onXxx()` 方法
3. `GameScene.h/.cpp` — 加 UI 触摸区域或按钮绑定
4. `CMakeLists.txt` — 加源文件

回退栈自动兼容，不需要额外配置。

---

## 五、新增存档字段

```cpp
// Model/SaveData.h — 加字段
int playCount = 0;

// SaveManager.cpp — save() 序列化
o.AddMember("playCount", sd.playCount, alloc);

// SaveManager.cpp — load() 反序列化（默认值兜底）
sd.playCount = o.HasMember("playCount") ? o["playCount"].GetInt() : 0;
```

`version` 字段保证老存档自动兼容。

---

## 六、新增场景

1. `View/XxxScene.h/.cpp` — 继承 Layer，实现 createScene() + init()
2. `GameManager.h/.cpp` — 加 `goToXxx()` 方法
3. `CMakeLists.txt` — 加源文件

---

## 七、卡牌样式修改

改 `CardSprite.cpp buildFaceUp()`：

```cpp
// 左上角小数字
auto* smallNum = Sprite::create("res/number/small_{color}_{value}.png");
smallNum->setAnchorPoint(Vec2(0, 1));
smallNum->setPosition(Vec2(14, h - 12));

// 右上角花色
auto* rightSuit = Sprite::create("res/suits/{suit}.png");
rightSuit->setAnchorPoint(Vec2(1, 1));
rightSuit->setPosition(Vec2(w - 14, h - 12));

// 中央偏下大数字
numberSprite_->setPosition(Vec2(w / 2, h / 2 - 30));
```

---

## 八、快速索引

| 需求 | 怎么改 |
|------|--------|
| 新关卡 | `level_N.json` + `level_index.json` 加条目 |
| 新布局模板 | `LevelManager` 加方法 + `generateCards` 注册 |
| 新卡牌类型 | `CardType` 枚举 + `MatchRule` + `CardSprite` |
| 新卡牌效果 | `CardEffect` 子类 + 挂到 `CardData.effects` |
| 新 Action | `CardAction` 子类 + `GameController` + `GameScene` + `CMakeLists` |
| 新回退方式 | `ActionManager` 加方法 或 `CompositeAction` |
| 新存档字段 | `SaveData` + `SaveManager::save/load` |
| 新场景 | `XxxScene` + `GameManager::goToXxx()` |
| 新按钮/UI | `GameScene::createUI()` 加 Label + Listener |
| 改卡牌样式 | `CardSprite::buildFaceUp()` |
| 改关卡位置 | JSON 的 `startY` / `startX` |
