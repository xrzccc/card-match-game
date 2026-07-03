#pragma once

#include "cocos2d.h"

/**
 * AppDelegate — 应用入口
 *
 * 负责：
 *   1. 初始化 cocos2d-x 引擎（导演、OpenGL、窗口）
 *   2. 设置设计分辨率：1080 × 2080，FIXED_WIDTH 策略
 *   3. 启动 GameScene
 */
class AppDelegate : private cocos2d::Application {
public:
    AppDelegate();
    virtual ~AppDelegate();

    /** 初始化 GL 上下文 */
    virtual void initGLContextAttrs() override;

    /** 应用启动：设置分辨率 → 创建场景 */
    virtual bool applicationDidFinishLaunching() override;

    /** 应用进入后台 */
    virtual void applicationDidEnterBackground() override;

    /** 应用回到前台 */
    virtual void applicationWillEnterForeground() override;
};
