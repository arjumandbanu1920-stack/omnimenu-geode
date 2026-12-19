#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/binding/ButtonSprite.hpp>

#include "Config.hpp"
#include "ModMenuPopup.hpp"
#include "EditPlayerPopup.hpp"

using namespace geode::prelude;

// Safe low-priority hooks so OmniMenu runs smoothly alongside jade.lite and other mod menus.

class $modify(OmniMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        if (!Mod::get()->getSettingValue<bool>("show-main-menu-button")) return true;

        auto win = CCDirector::sharedDirector()->getWinSize();
        auto spr = ButtonSprite::create("OM", "goldFont.fnt", "GJ_button_05.png", 0.7f);
        spr->setScale(0.75f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(OmniMenuLayer::onOpenMenu));

        auto menu = CCMenu::create();
        menu->setID("omnimenu-main-btn-menu"_spr);
        menu->setPosition({ 38.f, win.height - 34.f });
        menu->addChild(btn);
        this->addChild(menu, 10);
        return true;
    }

    void onOpenMenu(CCObject*) {
        if (auto p = ModMenuPopup::create()) p->show();
    }
};

class $modify(OmniPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        if (!Mod::get()->getSettingValue<bool>("show-pause-button")) return;

        auto win = CCDirector::sharedDirector()->getWinSize();

        auto menuSpr = ButtonSprite::create("Omni", "goldFont.fnt", "GJ_button_05.png", 0.55f);
        menuSpr->setScale(0.72f);
        auto menuBtn = CCMenuItemSpriteExtra::create(menuSpr, this, menu_selector(OmniPauseLayer::onOpenOmniMenu));

        auto editSpr = ButtonSprite::create("Edit", "goldFont.fnt", "GJ_button_01.png", 0.55f);
        editSpr->setScale(0.72f);
        auto editBtn = CCMenuItemSpriteExtra::create(editSpr, this, menu_selector(OmniPauseLayer::onOpenEditPlayer));

        auto menu = CCMenu::create();
        menu->setID("omnimenu-pause-btn-menu"_spr);
        menu->setPosition({ 42.f, win.height * 0.5f });
        menuBtn->setPosition({ 0.f, 18.f });
        editBtn->setPosition({ 0.f, -18.f });
        menu->addChild(menuBtn);
        menu->addChild(editBtn);
        this->addChild(menu, 12);
    }

    void onOpenOmniMenu(CCObject*) {
        if (auto p = ModMenuPopup::create()) p->show();
    }

    void onOpenEditPlayer(CCObject*) {
        if (auto p = EditPlayerPopup::create()) p->show();
    }
};

class $modify(OmniPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* fpsLabel = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        auto win = CCDirector::sharedDirector()->getWinSize();

        if (omnimenu::isEnabled("vis.show_fps")) {
            auto lbl = CCLabelBMFont::create("FPS: --", "chatFont.fnt");
            lbl->setID("omnimenu-fps-label"_spr);
            lbl->setAnchorPoint({ 0.f, 1.f });
            lbl->setScale(0.62f);
            lbl->setPosition({ 8.f, win.height - 6.f });
            this->addChild(lbl, 100);
            m_fields->fpsLabel = lbl;
        }

        if (Mod::get()->getSettingValue<bool>("show-hud-edit-button") &&
            !omnimenu::isEnabled("misc.hide_hud_btn")) {
            auto iconSpr = ButtonSprite::create("EP", "goldFont.fnt", "GJ_button_05.png", 0.5f);
            iconSpr->setScale(0.55f);
            auto btn = CCMenuItemSpriteExtra::create(iconSpr, this, menu_selector(OmniPlayLayer::onQuickEditPlayer));
            auto hudMenu = CCMenu::create();
            hudMenu->setID("omnimenu-hud-edit-menu"_spr);
            hudMenu->setPosition({ win.width - 28.f, win.height - 24.f });
            hudMenu->addChild(btn);
            this->addChild(hudMenu, 100);
        }

        if (omnimenu::isEnabled("player.instant_complete")) {
            this->playEndAnimationToPos({ 0.f, 0.f });
        }
        return true;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (omnimenu::isEnabled("player.noclip")) {
            omnimenu::getStats().noclipDeaths++;
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto& st = omnimenu::getStats();
        st.totalFrames++;
        st.frameTimer += dt;
        if (st.frameTimer >= 0.5) {
            st.currentFps = st.totalFrames / st.frameTimer;
            st.totalFrames = 0;
            st.frameTimer = 0.0;
            if (m_fields->fpsLabel) {
                m_fields->fpsLabel->setString(fmt::format("FPS: {:.0f}", st.currentFps).c_str());
            }
        }
    }

    void onQuickEditPlayer(CCObject*) {
        if (auto p = EditPlayerPopup::create()) p->show();
    }
};

class $modify(OmniGameStatsManager, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        if (omnimenu::isEnabled("lvl.unlock_icons") || omnimenu::isEnabled("lvl.unlock_colors")) {
            return true;
        }
        return GameStatsManager::isItemUnlocked(type, id);
    }
};

$on_mod(Loaded) {
    log::info("OmniMenu v1.0.0 loaded with {} features (Jade Lite co-op safe).", omnimenu::getFeatures().size());
}
