#pragma once

#include <vector>
#include <functional>
#include "Actions/CardAction.h"

/**
 * ActionManager — 动作回退管理器
 *
 * 维护一个已执行 Action 的栈，支持：
 *   - execute()：执行 Action 并压入历史栈
 *   - undo()：弹出最近一个 Action 并回退
 *   - clear()：清空历史（新游戏时）
 *
 * 设计细节：
 *   - 栈的大小可限制（默认无限制），防止内存膨胀
 *   - 每次 execute/undo 后触发回调，供 View 刷新
 */
class ActionManager {
public:
    using ActionCallback = std::function<void(CardAction*)>;

    ActionManager() = default;
    ~ActionManager();

    /**
     * 执行一个 Action 并压入回退栈
     * @param action 要执行的动作（ActionManager 接管所有权）
     * @param state  游戏状态
     * @return 执行是否成功（失败时 action 被删除）
     */
    bool execute(CardAction* action, GameState* state);

    /**
     * 回退最近一步操作
     * @param state 游戏状态
     * @return 回退是否成功（栈空时返回 false）
     */
    bool undo(GameState* state);

    /**
     * 回退 N 步（批量回退）
     * @return 实际回退的步数
     */
    int undoMultiple(GameState* state, int steps);

    /** 是否可以回退 */
    bool canUndo() const { return !history_.empty(); }

    /** 历史记录数量 */
    size_t getHistoryCount() const { return history_.size(); }

    /** 获取最近一个 Action（不弹出），没有返回 nullptr */
    CardAction* peekTopAction() const {
        return history_.empty() ? nullptr : history_.back();
    }

    /** 清空所有历史记录 */
    void clear();

    /** 设置最大历史记录数（超出时移除最早的记录） */
    void setMaxHistory(size_t max) { maxHistory_ = max; }
    size_t getMaxHistory() const { return maxHistory_; }

    // ── 回调 ──

    /** 当有 Action 被执行时触发 */
    void setOnActionExecuted(ActionCallback cb) { onActionExecuted_ = std::move(cb); }

    /** 当有 Action 被回退时触发 */
    void setOnActionUndone(ActionCallback cb) { onActionUndone_ = std::move(cb); }

private:
    std::vector<CardAction*> history_;
    size_t maxHistory_ = 100;  // 默认最多记录 100 步

    ActionCallback onActionExecuted_;
    ActionCallback onActionUndone_;

    /** 当超出最大历史数时，删除最早的记录 */
    void trimHistory();
};
