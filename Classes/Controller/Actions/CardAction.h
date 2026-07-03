#pragma once

#include <string>
#include "Model/GameState.h"

/**
 * CardAction — Command 模式抽象基类
 *
 * 所有游戏操作（匹配消除、替换底牌、抽牌等）都必须继承此类。
 * 子类需要实现：
 *   execute() — 执行操作，修改 GameState
 *   undo()    — 回退操作，将 GameState 恢复到执行前
 *
 * 设计要点：
 *   执行前由子类自行保存足够的"之前"状态，供 undo() 使用。
 *   Action 不持有 UI 引用，只操作数据模型。
 */
class CardAction {
public:
    virtual ~CardAction() = default;

    /**
     * 执行操作
     * @param state 游戏状态（会被修改）
     * @return 是否执行成功
     */
    virtual bool execute(GameState* state) = 0;

    /**
     * 回退操作
     * @param state 游戏状态（会被恢复到执行前）
     * @return 是否回退成功
     */
    virtual bool undo(GameState* state) = 0;

    /**
     * 获取操作的描述文字（用于调试和日志）
     */
    virtual std::string getDescription() const = 0;

    /**
     * 获取操作类型标识
     */
    enum class Type {
        REPLACE_BOTTOM,   // 手牌直接替换底牌
        MATCH_CARD,       // 主牌区匹配消除
        DRAW_CARD,        // 从备用堆抽牌
        CUSTOM            // 自定义扩展类型
    };

    virtual Type getType() const = 0;
};
