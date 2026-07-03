#include "LevelConfigManager.h"
#include "LevelManager.h"
#include "cocos2d.h"
#include "json/document.h"
#include <fstream>
#include <sstream>

USING_NS_CC;

LevelConfigManager* LevelConfigManager::getInstance() {
    static LevelConfigManager inst;
    return &inst;
}

bool LevelConfigManager::loadIndex(const std::string& filePath) {
    levels_.clear();

    std::string fullPath = FileUtils::getInstance()->fullPathForFilename(filePath);
    if (fullPath.empty()) return false;

    std::ifstream f(fullPath, std::ios::binary);
    if (!f.is_open()) return false;
    std::ostringstream ss;
    ss << f.rdbuf();
    f.close();

    rapidjson::Document doc;
    doc.Parse(ss.str().c_str());
    if (doc.HasParseError() || !doc.HasMember("levels")) return false;

    const rapidjson::Value& arr = doc["levels"];
    for (rapidjson::SizeType i = 0; i < arr.Size(); ++i) {
        const auto& o = arr[i];
        LevelConfig cfg;
        cfg.meta.id   = o["id"].GetInt();
        cfg.meta.name = o["name"].GetString();
        if (o.HasMember("icon")) cfg.meta.iconName = o["icon"].GetString();

        cfg.gameplay.layoutFile  = o["file"].GetString();
        cfg.gameplay.enableUndo  = o.HasMember("enableUndo")  ? o["enableUndo"].GetBool()  : true;
        cfg.gameplay.deckCount   = o.HasMember("deckCount")   ? o["deckCount"].GetInt()    : 24;
        cfg.gameplay.timeLimit   = o.HasMember("timeLimit")   ? o["timeLimit"].GetInt()    : 0;

        if (o.HasMember("stars")) {
            const auto& s = o["stars"];
            cfg.stars.target1 = s.HasMember("t1") ? s["t1"].GetInt() : 500;
            cfg.stars.target2 = s.HasMember("t2") ? s["t2"].GetInt() : 1000;
            cfg.stars.target3 = s.HasMember("t3") ? s["t3"].GetInt() : 2000;
        }

        levels_.push_back(cfg);
    }
    return true;
}

const LevelConfig* LevelConfigManager::getLevel(int id) const {
    for (auto& l : levels_) if (l.meta.id == id) return &l;
    return nullptr;
}

LayoutConfig LevelConfigManager::loadLayout(int levelId) const {
    const LevelConfig* cfg = getLevel(levelId);
    if (!cfg) return LayoutConfig();

    std::string fullPath = FileUtils::getInstance()->fullPathForFilename(cfg->gameplay.layoutFile);
    if (fullPath.empty()) return LayoutConfig();

    std::ifstream f(fullPath, std::ios::binary);
    if (!f.is_open()) return LayoutConfig();
    std::ostringstream ss;
    ss << f.rdbuf();
    f.close();

    rapidjson::Document doc;
    doc.Parse(ss.str().c_str());
    if (doc.HasParseError()) return LayoutConfig();

    LayoutConfig layout;
    if (doc.HasMember("name"))       layout.name       = doc["name"].GetString();
    if (doc.HasMember("template"))   layout.templateName = doc["template"].GetString();
    if (doc.HasMember("totalCards")) layout.totalCards = doc["totalCards"].GetInt();

    if (doc.HasMember("params")) {
        const auto& p = doc["params"];
        if (p.HasMember("rows"))      layout.params.rows      = p["rows"].GetInt();
        if (p.HasMember("startX"))    layout.params.startX    = p["startX"].GetFloat();
        if (p.HasMember("startY"))    layout.params.startY    = p["startY"].GetFloat();
        if (p.HasMember("spacingX"))  layout.params.spacingX  = p["spacingX"].GetFloat();
        if (p.HasMember("spacingY"))  layout.params.spacingY  = p["spacingY"].GetFloat();
    }

    if (doc.HasMember("cards") && doc["cards"].IsArray()) {
        const auto& arr = doc["cards"];
        for (rapidjson::SizeType i = 0; i < arr.Size(); ++i) {
            const auto& o = arr[i];
            CardConfig c;
            if (o.HasMember("id"))        c.id    = o["id"].GetInt();
            if (o.HasMember("value"))     c.value = o["value"].GetInt();
            if (o.HasMember("suit"))      c.suit  = o["suit"].GetInt();
            if (o.HasMember("x"))         c.x     = o["x"].GetFloat();
            if (o.HasMember("y"))         c.y     = o["y"].GetFloat();
            if (o.HasMember("faceUp"))    c.faceUp = o["faceUp"].GetBool();
            if (o.HasMember("type"))      c.type  = o["type"].GetString();
            if (o.HasMember("coveredBy")) {
                for (rapidjson::SizeType j = 0; j < o["coveredBy"].Size(); ++j)
                    c.coveredBy.push_back(o["coveredBy"][j].GetInt());
            }
            if (o.HasMember("covers")) {
                for (rapidjson::SizeType j = 0; j < o["covers"].Size(); ++j)
                    c.covers.push_back(o["covers"][j].GetInt());
            }
            layout.cards.push_back(c);
        }
    }

    return layout;
}
