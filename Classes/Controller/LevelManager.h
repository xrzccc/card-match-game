#pragma once

#include <vector>
#include "Model/LevelConfig.h"
#include "Model/CardData.h"

class LevelManager {
public:
    std::vector<CardData> generateCards(const LayoutConfig& config);
    void applyPyramidTemplate(LayoutConfig& config);
    void applyColumnTemplate(LayoutConfig& config, int numColumns);
    void applyInvertedPyramidTemplate(LayoutConfig& config, int count);
    void applyStackedInvertedTemplate(LayoutConfig& config);
};
