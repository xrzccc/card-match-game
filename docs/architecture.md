# 🃏 纸牌匹配消除游戏 — 程序设计文档

## 1. 项目概述

### 1.1 游戏玩法

| 区域 | 说明 |
|------|------|
| **主牌区 (Board)** | 布局由关卡 JSON 决定（列/金字塔/倒金字塔/自定义）。规则统一：下层压上层，最底部翻开可点击 |
| **底牌 (Current Card)** | 永远 1 张，±1 匹配目标 |
| **备用牌堆 (Deck)** | 抽牌来源，只出不进；`+ Card` 按钮随机补充到堆底 |

**核心操作：**
```
点击翻开牌 → ±1 匹配底牌 → 成功：匹配牌成新底牌，旧底牌消除，覆盖更新
点备用堆 → 抽牌换底牌
点 +Card → 随机牌加入备用堆底部
点 Menu → Level Select / Restart / Cancel
点 Undo → 回退上一步
```

**场景流程：**
```
MainMenu → LevelSelect → GameScene → 通关/卡住 → ResultScene → LevelSelect
                                    ↘ Menu → Level Select / Restart
```

### 1.2 技术栈

- cocos2d-x 3.17 / C++11 / rapidjson
- 设计分辨率 1080×2080，FIXED_WIDTH
- 主牌区 1080×1500 | 底牌区 1080×580
- 卡牌渲染：`card_general.png`(底) + `big_{c}_{v}.png`(中大数) + `small_{c}_{v}.png`(左上小数) + `{suit}.png`(右上花色)

---

## 2. 架构总览

```
                       GameManager（单例，场景切换中枢）
                    /    |    \      \
          ConfigMgr  SaveMgr  currentLevel  goToXxx()

┌─────────────────────────────────────────────────────────┐
│                     VIEW 层                              │
│  MainMenu / LevelSelect / GameScene / ResultScene        │
│  PileView(BOARD/SINGLE/STACK) / CardSprite(5层Sprite)    │
├─────────────────────────────────────────────────────────┤
│                  CONTROLLER 层                            │
│  GameController / LevelConfigManager / SaveManager /      │
│  LevelManager(3模板) / MatchRule(±1) / ActionManager      │
├─────────────────────────────────────────────────────────┤
│                    MODEL 层                               │
│  CardData(position/coveredBy/covers/type) / PileData /    │
│  GameState(cards_ map) / LevelConfig(meta/gameplay/stars) │
│  LayoutConfig / SaveData(version字段)                     │
│  全部纯 C++，零引擎依赖                                    │
└─────────────────────────────────────────────────────────┘
```

### 数据流（点击匹配）

```
触摸 → CardSprite → PileView → GameScene
  → GameController::onBoardCardClicked(cardId, pos)
  → state_.findCard → isClickable() (coveredBy.empty)
  → MatchRule ±1 验证（Wild 跳过）
  → MatchCardAction::execute
      ├── removeCard(cardId)
      ├── removeCard(oldBottomId)   // 旧底牌消除
      ├── updateCoverAfterRemove()  // 覆盖清空则翻开
      └── setBottomCard(matched)
  → onActionExecuted → onStateChanged → rebuildBoard
```

---

## 3. 关卡系统（数据驱动）

### 3.1 文件结构

```
Resources/levels/
├── level_index.json          ← 关卡索引（LevelSelect 读）
├── level_01_columns.json     ← 3列竖排
├── level_02_pyramid.json     ← 7层金字塔
└── level_03_inverted.json    ← 2个倒金字塔

保存路径（读写一致）：
  C:/Users/.../AppData/Local/CardMatchGame/save.json
```

### 3.2 关卡索引

```json
{
    "version": 1,
    "levels": [
        { "id":1, "name":"Three Columns",    "file":"levels/level_01_columns.json",
          "enableUndo":true, "deckCount":24, "timeLimit":0,
          "stars":{"t1":100,"t2":200,"t3":300} },
        { "id":2, "name":"Pyramid",           "file":"levels/level_02_pyramid.json", ... },
        { "id":3, "name":"Two Inverted Pyramids","file":"levels/level_03_inverted.json",... }
    ]
}
```

### 3.3 三种布局模板

| 模板 | 参数 | 覆盖规则 |
|------|------|----------|
| `columns` | totalCards, startY, spacingY | 下层压上层，每列底部翻开 |
| `pyramid` | rows, startX/Y, spacingX/Y | 下层压上层，底行翻开 |
| `inverted_pyramid` | rows, startY, spacingY | 下层压上层，尖端(末行1张)翻开 |

### 3.4 自定义布局

```json
{ "cards": [
    { "id":0, "value":7, "suit":0, "x":400, "y":1200, "coveredBy":[2,3] },
    { "id":2, "value":8, "suit":1, "x":350, "y":1300, "coveredBy":[] }
]}
```

### 3.5 加新关卡

只加 JSON，不改 C++：
```
level_N.json → level_index.json 加一条 → 完成
```

---

## 4. 场景和 UI

### 4.1 场景切换

```
AppDelegate → GameManager::init() → goToMainMenu()
MainMenuScene:       [ Start Game ] → goToLevelSelect()
LevelSelectScene:    动态按钮 → goToGame(id)
GameScene:           右上 [ Menu ] → Level Select / Restart
                     右下 +Card / 备用堆 / Undo
                     通关 → YOU WIN → 点击 → goToResult()
ResultScene:         评星 + 存档 + Next Level / Level Select
```

### 4.2 Menu 弹窗

GameScene 右上角 `[ Menu ]` → 半透明遮罩 + 3 选项：
- **Level Select** → 回关卡选择
- **Restart** → 重启本关
- **Cancel** / 点外面 → 关闭

### 4.3 卡牌样式

```
┌──────────────┐
│  7         ♠ │  左上：small 数字（14px边距）
│              │  右上：花色图标（14px边距）
│      7       │  中央偏下：big 数字
│              │
└──────────────┘
```

背面：蓝灰色调 card_general.png + 深色半透明遮罩。

---

## 5. Command 模式 — 回退系统

```
CardAction（抽象基类）
├── MatchCardAction      ← 匹配消除 + 覆盖更新 + 回退
├── DrawCardAction       ← 抽牌换底牌 + 旧底牌消除 + 回退
└── AddToSpareAction     ← 随机加牌到备用堆底 + 回退

ActionManager
├── history_: stack<CardAction*>
├── execute() → 压栈 → onActionExecuted
└── undo()    → 弹栈 → Action::undo() → onActionUndone
```

---

## 6. 模块职责表

| 层 | 文件 | 职责 |
|------|------|------|
| Model | `CardData.h` | id/value/suit/position/coveredBy/covers/type/faceUp |
| Model | `PileData.h` | 牌堆容器：add/remove/find，变更通知 |
| Model | `GameState.h` | cards_ map + bottomPile_ + sparePile_ + updateCoverAfterRemove() |
| Model | `LevelConfig.h` | LevelMeta / LevelGameplay / LevelStars / LayoutConfig |
| Model | `SaveData.h` | LevelSaveData(id/unlocked/star/bestScore)，version |
| Ctl | `GameManager.h/.cpp` | 单例，持 ConfigMgr+SaveMgr，场景切换 |
| Ctl | `LevelConfigManager.h/.cpp` | 只读，loadIndex + getLevel + loadLayout |
| Ctl | `SaveManager.h/.cpp` | 读写，load/save/unlock/setStar（路径统一） |
| Ctl | `LevelManager.h/.cpp` | 3 模板生成：pyramid/columns/inverted_pyramid |
| Ctl | `GameController.h/.cpp` | loadLevel + onClick + onDraw + onAddToSpare + onUndo |
| Ctl | `MatchRule.h/.cpp` | ±1 匹配（K↔A 循环，Wild 跳过） |
| Ctl | `ActionManager.h/.cpp` | 回退栈 + undoMultiple |
| Ctl | `MatchCardAction` | 匹配消除 + 覆盖更新 |
| Ctl | `DrawCardAction` | 抽牌换底牌 |
| Ctl | `AddToSpareAction` | 随机加牌到堆底 |
| View | `CardSprite.h/.cpp` | 5 层 Sprite 渲染 + 触摸 + MoveTo |
| View | `PileView.h/.cpp` | BOARD/SINGLE/STACK 三模式 |
| View | `GameScene.h/.cpp` | 主场景 + Menu弹窗 |
| View | `MainMenuScene.h/.cpp` | 标题 + Start |
| View | `LevelSelectScene.h/.cpp` | 动态按钮(config+saveData) |
| View | `ResultScene.h/.cpp` | 评星/解锁/存档/Next/LevelSelect |
| App | `AppDelegate.h/.cpp` | 引擎初始化 + 资源路径 + 启动流程 |

---

## 7. 关键设计决策

| 决策 | 说明 |
|------|------|
| 数据驱动 | 关卡=JSON，加关不改C++；配置/存档分离 |
| 覆盖方向 | 下层压上层，最底部翻开（全关卡统一） |
| 覆盖集中管理 | `updateCoverAfterRemove()` 一处处理 |
| 旧底牌消除 | 匹配/抽牌后直接消除，回退从Action恢复 |
| Position在Model | CardData.position，View只读不算 |
| 存档路径统一 | save/load都用 getWritablePath() |
| Menu弹窗 | 不用额外场景，GameScene内浮层 |
| Model零引擎依赖 | 可独立测试，换引擎只改View |
