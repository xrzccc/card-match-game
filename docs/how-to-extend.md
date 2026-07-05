# 🧩 扩展指南

---

## 一、新增关卡（不改 C++）

**第 1 步：创建牌局 JSON**

`Resources/levels/level_004_xxx.json`，选模板 + 参数：

```json
{ "template": "pyramid", "totalCards": 28,
  "params": { "rows": 7, "startX": 540, "startY": 1280, "spacingX": 130, "spacingY": 55 } }
```

可选模板：`columns` / `pyramid` / `inverted_pyramid` / `stacked_inverted`。

或自定义：
```json
{ "cards": [
    { "id":0, "value":7, "suit":0, "x":400, "y":1200, "coveredBy":[2,3] }
]}
```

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
if (card.type == CardType::WILD) return true;
```

GameController 已预留万能牌跳过匹配检查。

### 2.3 渲染

```cpp
// CardSprite.cpp buildFaceUp()
if (cardData_.type == CardType::WILD) {
    baseSprite_ = Sprite::create("res/wild_card.png");
    return;
}
```

### 2.4 关卡 JSON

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

---

## 三、新增布局模板

### 3.1 LevelManager 加方法

```cpp
// LevelManager.h
void applyDiamondTemplate(LayoutConfig& config, int count);

// LevelManager.cpp
void LevelManager::applyDiamondTemplate(LayoutConfig& config, int count) {
    // 生成 CardConfig 列表：计算 x, y, coveredBy, covers
    // 参考 applyStackedInvertedTemplate 的 Slot 辅助结构
}
```

### 3.2 注册

```cpp
// generateCards() 中
else if (cfg.templateName == "diamond") applyDiamondTemplate(cfg, 1);
```

### 3.3 关卡 JSON

```json
{ "template": "diamond", "totalCards": 16, "params": { ... } }
```

---

## 四、新增操作类型（带分数）

参考 `AddToSpareAction`，完整步骤：

1. `Actions/XxxAction.h/.cpp` — 继承 CardAction，实现 execute() + undo()，记录分数变化
2. `GameController.h/.cpp` — 加 `onXxx()` 方法，操作前更新 score/combo
3. `GameController::onUndo()` — 按 Action type 恢复分数
4. `GameScene` — 加 UI 触摸区域或按钮
5. `CMakeLists.txt` — 加源文件

---

## 五、新增回退类型

### 批量回退

```cpp
actionManager_.undoMultiple(&state_, 3);
```

### 按类型过滤

```cpp
bool ActionManager::undoByType(GameState* s, CardAction::Type t) { ... }
```

### 宏指令

```cpp
class CompositeAction : public CardAction {
    std::vector<CardAction*> subs_;  // 多个操作原子回退
};
```

---

## 六、新增存档字段

```cpp
// SaveData.h — 加字段
int playCount = 0;

// SaveManager.cpp — save()
o.AddMember("playCount", sd.playCount, alloc);

// SaveManager.cpp — load()（默认值兜底）
sd.playCount = o.HasMember("playCount") ? o["playCount"].GetInt() : 0;
```

`version` 字段自动兼容老存档。

---

## 七、卡牌样式修改

```cpp
// CardSprite.cpp buildFaceUp()
// 左上角 small 数字
smallNum->setAnchorPoint(Vec2(0, 1));
smallNum->setPosition(Vec2(14, h - 12));

// 右上角花色
rightSuit->setAnchorPoint(Vec2(1, 1));
rightSuit->setPosition(Vec2(w - 14, h - 12));

// 中央偏下 big 数字
numberSprite_->setPosition(Vec2(w / 2, h / 2 - 30));
```

---

## 八、快速索引

| 需求 | 怎么改 |
|------|--------|
| 新关卡 | `level_N.json` + `level_index.json` |
| 新模板 | `LevelManager` 加方法 + 注册 |
| 新卡牌类型 | `CardType` + `MatchRule` + `CardSprite` |
| 新卡牌效果 | `CardEffect` 子类 + `CardData.effects` |
| 新 Action | `CardAction` 子类 + `GameController` + 分数处理 |
| 新回退方式 | `ActionManager` 加方法 / `CompositeAction` |
| 新存档字段 | `SaveData` + `SaveManager::save/load` |
| 新场景 | `XxxScene` + `GameManager::goToXxx()` |
| 新按钮 | `GameScene::createUI()` 加 Label + Listener |
| 改卡牌样式 | `CardSprite::buildFaceUp()` |
| 调关卡布局 | JSON 的 `startY` / `spacingY` |
| 改匹配规则 | `MatchRule::canMatchWithBottom()` |
