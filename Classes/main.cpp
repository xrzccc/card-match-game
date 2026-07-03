/**
 * main.cpp — 程序入口
 *
 * cocos2d-x 3.17 应用入口。
 * Win32 GUI 应用使用 WinMain 作为入口点。
 */

#include "AppDelegate.h"
#include "cocos2d.h"

USING_NS_CC;

int WINAPI WinMain(_In_ HINSTANCE hInstance,
                   _In_opt_ HINSTANCE hPrevInstance,
                   _In_ LPSTR lpCmdLine,
                   _In_ int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    AppDelegate app;
    return Application::getInstance()->run();
}
