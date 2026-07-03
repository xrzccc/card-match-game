#include "AppDelegate.h"
#include "View/MainMenuScene.h"
#include "Controller/GameManager.h"
#include "CCFileUtils.h"
#include <windows.h>

USING_NS_CC;

// 设计尺寸常量
static const int DESIGN_WIDTH  = 1080;
static const int DESIGN_HEIGHT = 2080;

AppDelegate::AppDelegate() {
}

AppDelegate::~AppDelegate() {
}

void AppDelegate::initGLContextAttrs() {
    // 设置 OpenGL 上下文属性
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 0};
    GLView::setGLContextAttrs(glContextAttrs);
}

bool AppDelegate::applicationDidFinishLaunching() {
    // 1. 初始化导演
    auto* director = Director::getInstance();
    auto* glview = director->getOpenGLView();

    if (!glview) {
        // 创建窗口：1080 × 2080
        glview = GLViewImpl::createWithRect(
            "Card Match",
            Rect(0, 0, DESIGN_WIDTH, DESIGN_HEIGHT),
            0.5f  // 缩放因子
        );
        director->setOpenGLView(glview);
    }

    // 2. 设置设计分辨率（FIXED_WIDTH：宽度固定，高度自适应）
    glview->setDesignResolutionSize(
        DESIGN_WIDTH,
        DESIGN_HEIGHT,
        ResolutionPolicy::FIXED_WIDTH
    );

    // 3. 启用帧率显示（调试用，发布时关闭）
    director->setDisplayStats(true);

    // 4. 设置帧率
    director->setAnimationInterval(1.0f / 60.0f);

    // 5. 设置资源搜索路径 — 获取 exe 所在目录
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    std::string exeDir(exePath);
    size_t lastSlash = exeDir.find_last_of("\\/");
    if (lastSlash != std::string::npos) {
        exeDir = exeDir.substr(0, lastSlash + 1);
    }
    FileUtils::getInstance()->addSearchPath(exeDir);
    FileUtils::getInstance()->addSearchPath(exeDir + "res/");
    FileUtils::getInstance()->addSearchPath(exeDir + "Resources/");

    // 6. 初始化 GameManager（加载关卡索引 + 存档）
    GameManager::getInstance()->init();

    // 7. 启动主菜单
    GameManager::getInstance()->goToMainMenu();

    return true;
}

void AppDelegate::applicationDidEnterBackground() {
    // 暂停游戏
    Director::getInstance()->stopAnimation();
}

void AppDelegate::applicationWillEnterForeground() {
    // 恢复游戏
    Director::getInstance()->startAnimation();
}
