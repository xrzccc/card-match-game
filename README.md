# 🃏 Card Match Game — 纸牌匹配消除游戏

基于 cocos2d-x 3.17 的状态驱动型卡牌消除游戏。

## 项目结构

```
E:/game/
├── docs/
│   ├── architecture.md          # 架构设计文档
│   └── how-to-extend.md         # 扩展指南（如何新增卡牌类型和回退功能）
├── Classes/
│   ├── Model/                   # 数据层（纯 C++，不依赖引擎）
│   │   ├── CardData.h           # 卡牌数据模型
│   │   ├── PileData.h           # 牌堆数据模型
│   │   └── GameState.h          # 游戏全局状态
│   ├── Controller/              # 逻辑层
│   │   ├── Actions/             # Command 模式 Action 类
│   │   │   ├── CardAction.h     # Action 抽象基类
│   │   │   ├── MatchCardAction.h/.cpp
│   │   │   ├── ReplaceBottomAction.h/.cpp
│   │   │   └── DrawCardAction.h/.cpp
│   │   ├── ActionManager.h/.cpp # 回退栈管理器
│   │   ├── MatchRule.h/.cpp     # 匹配规则（±1）
│   │   └── GameController.h/.cpp# 游戏主控制器
│   ├── View/                    # 视图层（cocos2d 渲染）
│   │   ├── CardSprite.h/.cpp    # 单张卡牌渲染
│   │   ├── PileView.h/.cpp      # 牌堆布局容器
│   │   └── GameScene.h/.cpp     # 主场景
│   ├── AppDelegate.h/.cpp       # 应用入口
│   └── main.cpp                 # WinMain
├── Resources/cards/             # 卡牌图片资源（可选）
├── CMakeLists.txt
└── README.md
```

## 构建

### 前置条件
- cocos2d-x 3.17
- CMake 3.6+
- Visual Studio 2015+ (Windows) 或 Xcode (macOS)

### 步骤

```bash
# 1. 设置 cocos2d-x 路径
export COCOS2D_ROOT=/path/to/cocos2d-x-3.17

# 2. 构建
mkdir build && cd build
cmake .. -DCOCOS2D_ROOT=$COCOS2D_ROOT
cmake --build .
```

## 核心架构

- **MVC 三层分离**：Model（纯数据）、Controller（业务逻辑）、View（渲染）
- **Command 模式**：所有操作封装为 CardAction，天然支持回退
- **观察者模式**：Model 变更通过回调通知 View 刷新

## 文档

- [架构设计文档](docs/architecture.md)
- [扩展指南](docs/how-to-extend.md)
