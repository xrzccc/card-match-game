# 🃏 纸牌匹配消除游戏 — 程序设计文档

## 1. 项目概述

### 1.1 游戏玩法

| 区域 | 说明 |
|------|------|
| **主牌区 (Board)** | 布局由关卡 JSON 决定（4 种模板）。规则统一：下层压上层，最底部翻开可点击 |
| **底牌 (Current Card)** | 永远 1 张，±1 匹配目标 |
| **备用牌堆 (Deck)** | 抽牌来源，只出不进；`+ Card` 按钮随机补充到堆底 |

**核心操作：**
```
点击翻开牌 → ±1 匹配底牌 → 成功：匹配牌成新底牌，旧底牌消除，覆盖更新，+分
点备用堆 → 抽牌换底牌（断连）
点 +Card → 随机牌加底（-50分，不断连）
点 Undo → 回退（恢复分数和combo）
点 Menu → Level Select / Restart / Cancel
```

**场景流程：**
```
MainMenu → LevelSelect → GameScene → 通关 → ResultScene(评星/解锁)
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
│  PileView(BOARD/SINGLE/STACK) / CardSprite(4层Sprite)    │
├─────────────────────────────────────────────────────────┤
│                  CONTROLLER 层                            │
│  GameController / LevelConfigManager / SaveManager /      │
│  LevelManager(4模板) / MatchRule(±1) / ActionManager      │
├─────────────────────────────────────────────────────────┤
│                    MODEL 层                               │
│  CardData(position/coveredBy/covers/type) / PileData /    │
│  GameState(cards_ map) / LevelConfig(meta/gameplay/stars) │
│  LayoutConfig / SaveData(version字段)                     │
│  全部纯 C++，零引擎依赖                                    │
└─────────────────────────────────────────────────────────┘
```

---

## 3. 关卡系统（数据驱动）

### 3.1 文件结构

```
Resources/levels/
├── level_index.json          ← 关卡索引（LevelSelect 读）
├── level_01_columns.json     ← 3列竖排（28张）
├── level_02_pyramid.json     ← 7层金字塔（28张）
└── level_03_inverted.json    ← 2个上下排列倒金字塔（30张）

存档路径：
  C:/Users/.../AppData/Local/CardMatchGame/save.json
```

### 3.2 四种布局模板

| 模板 | 关卡 | 参数 | 覆盖规则 |
|------|------|------|----------|
| `columns` | Lv1 | totalCards, startY, spacingY | 下层压上层，每列底部翻开 |
| `pyramid` | Lv2 | rows, startX/Y, spacingX/Y | 下层压上层，底行翻开 |
| `inverted_pyramid` | — | rows, startY, spacingY, count | 下层压上层，尖端翻开 |
| `stacked_inverted` | Lv3 | rows, startY, spacingY | 上下两个倒金字塔，各自覆盖 |

### 3.3 自定义布局

```json
{ "cards": [
    { "id":0, "value":7, "suit":0, "x":400, "y":1200, "coveredBy":[2,3] },
    { "id":2, "value":8, "suit":1, "x":350, "y":1300, "coveredBy":[] }
]}
```

### 3.4 加新关卡

```
level_N.json → level_index.json 加一条 → 完成，不改 C++
```

---

## 4. Command 模式 — 回退系统

```
CardAction（抽象基类）
├── MatchCardAction      ← 匹配消除 + 覆盖更新 + 分数恢复
├── DrawCardAction       ← 抽牌换底牌 + 旧底牌消除
└── AddToSpareAction     ← 随机加牌（-50分，可回退）

ActionManager
├── history_: stack<CardAction*>
├── execute() → 压栈 → onActionExecuted
└── undo()    → 弹栈 → Action::undo() → onActionUndone
```

---

## 5. 分数系统

| 操作 | 分数 | combo |
|------|------|-------|
| 匹配成功 | +100 × combo | combo++ |
| 抽牌 | 0 | combo = 0（断连） |
| +Card | -50 | 不变 |
| Undo 匹配 | 扣回分数 | 恢复匹配前 combo |
| Undo +Card | +50 | 不变 |
| 通关 | 当前分 = 最终分 | — |

评星：通关分数对照关卡配置 `stars.target1/2/3`，取最高星存档。

---

## 6. 场景和 UI

### 6.1 场景切换

```
AppDelegate → GameManager::init() → goToMainMenu()
MainMenuScene:       [ Start Game ] → goToLevelSelect()
LevelSelectScene:    动态按钮 → goToGame(id)
GameScene:           右上 [ Menu ] → Level Select / Restart
                     右下 +Card / 备用堆 / Undo
                     左下 状态栏（Cards/Spare/Score/Combo）
                     通关 → YOU WIN → 点击 → goToResult()
ResultScene:         评星 + 存档 + Next Level / Level Select
```

### 6.2 Menu 弹窗

GameScene 右上角 `[ Menu ]` → 半透明遮罩 + 3 选项：
- **Level Select** — 回关卡选择
- **Restart** — 重启本关
- **Cancel** / 点外面 — 关闭

### 6.3 卡牌样式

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

## 7. 模块职责表

| 层 | 文件 | 职责 |
|------|------|------|
| Model | `CardData.h` | id/value/suit/position/coveredBy/covers/type/faceUp |
| Model | `PileData.h` | 牌堆容器：add/remove/find，变更通知 |
| Model | `GameState.h` | cards_ map + bottomPile_ + sparePile_ + updateCoverAfterRemove() |
| Model | `LevelConfig.h` | LevelMeta / LevelGameplay / LevelStars / LayoutConfig / CardConfig |
| Model | `SaveData.h` | LevelSaveData(id/unlocked/star/bestScore/version) |
| Ctl | `GameManager` | 单例，持 ConfigMgr+SaveMgr，场景切换 |
| Ctl | `LevelConfigManager` | 只读，loadIndex + getLevel + loadLayout |
| Ctl | `SaveManager` | 读写，load/save/unlock/setStar（路径统一） |
| Ctl | `LevelManager` | 4 模板：pyramid/columns/inverted_pyramid/stacked_inverted |
| Ctl | `GameController` | loadLevel + onClick + onDraw + onAddToSpare + onUndo + 分数系统 |
| Ctl | `MatchRule` | ±1 匹配（K↔A 循环，Wild 跳过） |
| Ctl | `ActionManager` | 回退栈 + undoMultiple |
| Ctl | `MatchCardAction` | 匹配消除 + 覆盖更新 + 分数回退 |
| Ctl | `DrawCardAction` | 抽牌换底牌 |
| Ctl | `AddToSpareAction` | 随机加牌到堆底 |
| View | `CardSprite` | 4 层 Sprite 渲染 + 触摸 + MoveTo |
| View | `PileView` | BOARD/SINGLE/STACK 三模式 |
| View | `GameScene` | 主场景 + Menu弹窗 + 状态栏 |
| View | `MainMenuScene` | 标题 + Start |
| View | `LevelSelectScene` | 动态按钮(config+saveData) |
| View | `ResultScene` | 评星/解锁/存档/Next/LevelSelect |
| App | `AppDelegate` | 引擎初始化 + 资源路径 + 启动流程 |

---

## 8. 关键设计决策

| 决策 | 说明 |
|------|------|
| 数据驱动关卡 | 关卡=JSON，加关不改C++；配置/存档分离 |
| 覆盖方向 | 下层压上层，最底部翻开（全关卡统一） |
| 覆盖集中管理 | `updateCoverAfterRemove()` 一处处理 |
| 旧底牌消除 | 匹配/抽牌后直接消除，回退从Action恢复 |
| Position在Model | CardData.position，View只读不算 |
| 存档路径统一 | save/load都用 getWritablePath() |
| Menu弹窗 | 不用额外场景，GameScene内浮层 |
| 分数/回退深度耦合 | Action 保存 combo 和分数增减，undo 完整恢复 |
| Model零引擎依赖 | 可独立测试，换引擎只改View |
