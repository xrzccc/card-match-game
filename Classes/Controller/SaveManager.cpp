#include "SaveManager.h"
#include "cocos2d.h"
#include "json/document.h"
#include "json/stringbuffer.h"
#include "json/writer.h"
#include <fstream>

USING_NS_CC;

SaveManager* SaveManager::getInstance() {
    static SaveManager inst;
    return &inst;
}

bool SaveManager::load(const std::string& filePath) {
    data_.levels.clear();

    std::string fullPath = FileUtils::getInstance()->getWritablePath() + filePath;
    std::ifstream f(fullPath, std::ios::binary);
    if (!f.is_open()) return false;  // 第一次运行没有存档

    std::string jsonStr((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    f.close();

    rapidjson::Document doc;
    doc.Parse(jsonStr.c_str());
    if (doc.HasParseError()) return false;

    data_.version = doc.HasMember("version") ? doc["version"].GetInt() : 1;

    if (doc.HasMember("levels") && doc["levels"].IsArray()) {
        for (auto& o : doc["levels"].GetArray()) {
            LevelSaveData sd;
            sd.id       = o["id"].GetInt();
            sd.unlocked = o.HasMember("unlocked") ? o["unlocked"].GetBool() : false;
            sd.star     = o.HasMember("star")     ? o["star"].GetInt()     : 0;
            sd.bestScore = o.HasMember("bestScore") ? o["bestScore"].GetInt() : 0;
            data_.levels.push_back(sd);
        }
    }
    return true;
}

bool SaveManager::save(const std::string& filePath) {
    rapidjson::Document doc;
    doc.SetObject();
    auto& alloc = doc.GetAllocator();
    doc.AddMember("version", data_.version, alloc);

    rapidjson::Value arr(rapidjson::kArrayType);
    for (auto& sd : data_.levels) {
        rapidjson::Value o(rapidjson::kObjectType);
        o.AddMember("id", sd.id, alloc);
        o.AddMember("unlocked", sd.unlocked, alloc);
        o.AddMember("star", sd.star, alloc);
        o.AddMember("bestScore", sd.bestScore, alloc);
        arr.PushBack(o, alloc);
    }
    doc.AddMember("levels", arr, alloc);

    rapidjson::StringBuffer buf;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buf);
    doc.Accept(writer);

    std::string fullPath = FileUtils::getInstance()->getWritablePath() + filePath;
    std::ofstream f(fullPath, std::ios::binary);
    if (!f.is_open()) return false;
    f << buf.GetString();
    f.close();
    return true;
}

LevelSaveData* SaveManager::getSave(int levelId) {
    for (auto& sd : data_.levels) if (sd.id == levelId) return &sd;
    return nullptr;
}

bool SaveManager::isUnlocked(int levelId) const {
    for (auto& sd : data_.levels) if (sd.id == levelId) return sd.unlocked;
    return (levelId == 1);  // 第 1 关默认解锁
}

void SaveManager::unlockLevel(int levelId) {
    ensureLevel(levelId);
    for (auto& sd : data_.levels) if (sd.id == levelId) { sd.unlocked = true; return; }
}

void SaveManager::setStar(int levelId, int star) {
    ensureLevel(levelId);
    for (auto& sd : data_.levels) {
        if (sd.id == levelId) { if (star > sd.star) sd.star = star; return; }
    }
}

void SaveManager::setBestScore(int levelId, int score) {
    ensureLevel(levelId);
    for (auto& sd : data_.levels) {
        if (sd.id == levelId) { if (score > sd.bestScore) sd.bestScore = score; return; }
    }
}

void SaveManager::ensureLevel(int levelId) {
    for (auto& sd : data_.levels) if (sd.id == levelId) return;
    LevelSaveData sd;
    sd.id = levelId;
    sd.unlocked = (levelId == 1);
    data_.levels.push_back(sd);
}
