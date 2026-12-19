#pragma once

#include <Geode/Geode.hpp>
#include "Config.hpp"

class EditPlayerPopup : public geode::Popup<> {
protected:
    std::vector<cocos2d::CCSprite*> m_modeBgs;
    std::vector<cocos2d::CCNode*> m_speedNodes;
    std::vector<cocos2d::CCSprite*> m_toggleBgs;

    bool setup() override;
    void addCornerFrames();
    void buildGamemodeRow();
    void buildSpeedRow();
    void buildToggleRow();
    void refreshVisuals();
    void applyToActivePlayer();

    void onSelectMode(cocos2d::CCObject* sender);
    void onSelectSpeed(cocos2d::CCObject* sender);
    void onToggleFlag(cocos2d::CCObject* sender);
    void onConfirm(cocos2d::CCObject* sender);

public:
    static EditPlayerPopup* create();
};
