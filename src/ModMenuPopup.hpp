#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <string>

class ModMenuPopup : public geode::Popup<> {
protected:
    std::string m_activeCategory = "All";
    geode::ScrollLayer* m_scroll = nullptr;
    cocos2d::CCLabelBMFont* m_countLabel = nullptr;

    bool setup() override;
    void buildCategoryBar();
    void rebuildFeatureList();

    void onCategory(cocos2d::CCObject* sender);
    void onToggleFeature(cocos2d::CCObject* sender);
    void onOpenEditPlayer(cocos2d::CCObject* sender);
    void onResetAll(cocos2d::CCObject* sender);

public:
    static ModMenuPopup* create();
};
