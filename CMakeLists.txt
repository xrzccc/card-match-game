cmake_minimum_required(VERSION 3.6)

project(CardMatchGame)

set(APP_NAME CardMatchGame)

# C++11
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ═══════════════════════════════════════════════════════════
# cocos2d-x 路径
# ═══════════════════════════════════════════════════════════
if(NOT DEFINED COCOS2D_ROOT)
    if(EXISTS "${CMAKE_SOURCE_DIR}/../cocos2d-x-3.17.2")
        set(COCOS2D_ROOT "${CMAKE_SOURCE_DIR}/../cocos2d-x-3.17.2")
    else()
        message(FATAL_ERROR "COCOS2D_ROOT not set")
    endif()
endif()

message(STATUS "Using cocos2d-x at: ${COCOS2D_ROOT}")

# Include cocos2d-x CMake modules
list(APPEND CMAKE_MODULE_PATH "${COCOS2D_ROOT}/cmake/Modules")
include(CocosBuildSet)

# Add cocos2d-x engine
add_subdirectory(${COCOS2D_ROOT} ${CMAKE_BINARY_DIR}/cocos2d)

# ═══════════════════════════════════════════════════════════
# 源文件
# ═══════════════════════════════════════════════════════════
set(GAME_SOURCES
    Classes/Controller/Actions/ReplaceBottomAction.cpp
    Classes/Controller/Actions/MatchCardAction.cpp
    Classes/Controller/Actions/DrawCardAction.cpp
    Classes/Controller/Actions/AddToSpareAction.cpp
    Classes/Controller/ActionManager.cpp
    Classes/Controller/LevelManager.cpp
    Classes/Controller/LevelConfigManager.cpp
    Classes/Controller/SaveManager.cpp
    Classes/Controller/GameManager.cpp
    Classes/Controller/MatchRule.cpp
    Classes/Controller/GameController.cpp
    Classes/View/CardSprite.cpp
    Classes/View/PileView.cpp
    Classes/View/GameScene.cpp
    Classes/View/MainMenuScene.cpp
    Classes/View/LevelSelectScene.cpp
    Classes/View/ResultScene.cpp
    Classes/AppDelegate.cpp
    Classes/main.cpp
)

set(GAME_HEADERS
    Classes/Model/CardData.h
    Classes/Model/PileData.h
    Classes/Model/GameState.h
    Classes/Controller/Actions/CardAction.h
    Classes/Controller/Actions/ReplaceBottomAction.h
    Classes/Controller/Actions/MatchCardAction.h
    Classes/Controller/Actions/DrawCardAction.h
    Classes/Controller/ActionManager.h
    Classes/Controller/MatchRule.h
    Classes/Controller/GameController.h
    Classes/View/CardSprite.h
    Classes/View/PileView.h
    Classes/View/GameScene.h
    Classes/AppDelegate.h
)

# ═══════════════════════════════════════════════════════════
# 可执行文件
# ═══════════════════════════════════════════════════════════
add_executable(${APP_NAME} WIN32 ${GAME_SOURCES} ${GAME_HEADERS})

# UTF-8 源文件编码
target_compile_options(${APP_NAME} PRIVATE /utf-8)

# Include 路径
target_include_directories(${APP_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/Classes
    ${COCOS2D_ROOT}/cocos
    ${COCOS2D_ROOT}/cocos/2d
    ${COCOS2D_ROOT}/cocos/ui
    ${COCOS2D_ROOT}/cocos/platform
    ${COCOS2D_ROOT}/cocos/base
    ${COCOS2D_ROOT}/cocos/math
    ${COCOS2D_ROOT}/extensions
)

# 使用 cocos2d-x 的编译选项和宏
use_cocos2dx_compile_define(${APP_NAME})
use_cocos2dx_compile_options(${APP_NAME})

# 链接 cocos2d + 外部依赖（静态库不会传递依赖）
target_link_libraries(${APP_NAME} cocos2d external)

# cocos2d-x 应用配置
setup_cocos_app_config(${APP_NAME})

# ═══════════════════════════════════════════════════════════
# 复制资源和依赖 DLL
# ═══════════════════════════════════════════════════════════
add_custom_command(TARGET ${APP_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/res"
    "$<TARGET_FILE_DIR:${APP_NAME}>/res"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/Resources"
    "$<TARGET_FILE_DIR:${APP_NAME}>/Resources"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${COCOS2D_ROOT}/external/win32-specific/gles/prebuilt/glew32.dll"
    "${COCOS2D_ROOT}/external/win32-specific/zlib/prebuilt/zlib1.dll"
    "${COCOS2D_ROOT}/external/win32-specific/OggDecoder/prebuilt/libogg.dll"
    "${COCOS2D_ROOT}/external/win32-specific/OggDecoder/prebuilt/libvorbis.dll"
    "${COCOS2D_ROOT}/external/win32-specific/OggDecoder/prebuilt/libvorbisfile.dll"
    "$<TARGET_FILE_DIR:${APP_NAME}>"
)
