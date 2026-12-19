#pragma once

#include <string>
#include <vector>

namespace omnimenu {

enum class Gamemode {
    Cube = 0,
    Ship,
    Ball,
    UFO,
    Wave,
    Robot,
    Spider,
    Swing
};

struct FeatureDef {
    const char* id;
    const char* name;
    const char* category;
    const char* description;
    bool defaultEnabled;
    bool isSlider;
    double minVal;
    double maxVal;
    double defaultVal;
};

struct EditPlayerState {
    Gamemode mode = Gamemode::Cube;
    int speedIndex = 1; // 0=0.5x, 1=1x, 2=2x, 3=3x, 4=4x
    bool platformer = false;
    bool mini = false;
    bool upsideDown = false;
    bool reversed = false;
    bool bypassPortals = false;
};

const std::vector<FeatureDef>& getFeatures();
const std::vector<std::string>& getCategories();

bool isEnabled(const char* id);
void setEnabled(const char* id, bool value);

double getFloat(const char* id);
void setFloat(const char* id, double value);

void resetAllDefaults();
EditPlayerState& getEditState();

// Runtime stats for HUD/noclip
struct RuntimeStats {
    int noclipDeaths = 0;
    int clicksThisSecond = 0;
    int totalFrames = 0;
    double frameTimer = 0.0;
    double currentFps = 60.0;
};
RuntimeStats& getStats();

} // namespace omnimenu
