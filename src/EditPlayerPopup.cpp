#include "EditPlayerPopup.hpp"
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/binding/PlayerObject.hpp>
#include <Geode/binding/ButtonSprite.hpp>

using namespace geode::prelude;

namespace {
    const ccColor3B kCyanActive = { 54, 224, 224 };
    const ccColor3B kGrayIdle   = { 172, 178, 188 };
    const ccColor3B kSlateBg    = { 44, 48, 60 };
    const ccColor3B kCornerBlue = { 56, 208, 255 };

    constexpr float kSpeedMultipliers[5] = { 0.5f, 1.0f, 2.0f, 3.0f, 4.0f };

    const char* kModeFrames[8] = {
        "gj_iconBtn_off_001.png",
        "gj_shipBtn_off_001.png",
        "gj_ballBtn_off_001.png",
        "gj_birdBtn_off_001.png",
        "gj_dartBtn_off_001.png",
        "gj_robotBtn_off_001.png",
        "gj_spiderBtn_off_001.png",
        "gj_swingBtn_off_001.png"
    };

    const char* kModeLabels[8] = {
        "Cube", "Ship", "Ball", "UFO", "Wave", "Robot", "Spider", "Swing"
    };

    const char* kToggleLabels[5] = {
        "TOGGLE\nPLAT.",
        "TOGGLE\nSIZE",
        "TOGGLE\nGRAVITY",
        "REVERSE\nDIRECTION",
        "TOGGLE\nPORTALS"
    };

    CCSprite* makeCircleDisc(float radius, ccColor3B fill) {
        auto disc = CCSprite::create("GJ_button_04.png");
        if (!disc) {
            auto node = CCDrawNode::create();
            node->drawDot(ccp(radius, radius), radius, ccc4f(fill.r/255.f, fill.g/255.f, fill.b/255.f, 1.f));
            disc = CCSprite::create();
            disc->setContentSize({ radius * 2.f, radius * 2.f });
            disc->addChild(node);
            return disc;
        }
        disc->setColor(fill);
        disc->setScale((radius * 2.f) / disc->getContentSize().width);
        return disc;
    }

    CCDrawNode* makeChevronGroup(int index) {
        auto dn = CCDrawNode::create();
        int count = (index == 0) ? 1 : index;
        ccColor4F col;
        switch (index) {
            case 0: col = ccc4f(0.84f, 0.65f, 0.14f, 1.f); break; // 0.5x Gold
            case 1: col = ccc4f(0.16f, 0.64f, 0.85f, 1.f); break; // 1x Blue
            case 2: col = ccc4f(0.24f, 0.72f, 0.24f, 1.f); break; // 2x Green
            case 3: col = ccc4f(0.68f, 0.36f, 0.78f, 1.f); break; // 3x Purple
            default: col = ccc4f(0.92f, 0.12f, 0.10f, 1.f); break; // 4x Red
        }
        float w = 16.f;
        float h = 24.f;
        float step = 12.f;
        float totalW = w + (count - 1) * step;
        float startX = -totalW * 0.5f;

        for (int i = 0; i < count; ++i) {
            float x = startX + i * step;
            CCPoint pts[6];
            if (index == 0) {
                // Reverse gold chevron (<) for 0.5x speed
                pts[0] = ccp(x + w, h);
                pts[1] = ccp(x + w * 0.45f, h);
                pts[2] = ccp(x, 0.f);
                pts[3] = ccp(x + w * 0.45f, -h);
                pts[4] = ccp(x + w, -h);
                pts[5] = ccp(x + w * 0.55f, 0.f);
            } else {
                // Forward chevron (>)
                pts[0] = ccp(x, h);
                pts[1] = ccp(x + w * 0.55f, h);
                pts[2] = ccp(x + w, 0.f);
                pts[3] = ccp(x + w * 0.55f, -h);
                pts[4] = ccp(x, -h);
                pts[5] = ccp(x + w * 0.45f, 0.f);
            }
            dn->drawPolygon(pts, 6, col, 1.8f, ccc4f(1.f, 1.f, 1.f, 0.92f));
        }
        dn->setContentSize({ totalW + 18.f, h * 2.f + 8.f });
        return dn;
    }
}

EditPlayerPopup* EditPlayerPopup::create() {
    auto ret = new EditPlayerPopup();
    if (ret && ret->initAnchored(470.f, 275.f, "", "GJ_square01.png")) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool EditPlayerPopup::setup() {
    this->setID("edit-player-popup"_spr);

    // Replace default background tint with dark slate matching reference screenshot
    if (m_bgSprite) {
        m_bgSprite->setColor(kSlateBg);
    }

    auto win = m_mainLayer->getContentSize();
    auto title = CCLabelBMFont::create("EDIT PLAYER", "bigFont.fnt");
    title->setScale(0.78f);
    title->setPosition({ win.width * 0.5f, win.height - 28.f });
    m_mainLayer->addChild(title, 5);

    addCornerFrames();
    buildGamemodeRow();
    buildSpeedRow();
    buildToggleRow();

    // Green OK button at bottom
    auto okSpr = ButtonSprite::create("OK", "goldFont.fnt", "GJ_button_01.png", 1.0f);
    okSpr->setScale(0.88f);
    auto okBtn = CCMenuItemSpriteExtra::create(okSpr, this, menu_selector(EditPlayerPopup::onConfirm));
    okBtn->setPosition({ win.width * 0.5f, 28.f });
    m_buttonMenu->addChild(okBtn);

    refreshVisuals();
    return true;
}

void EditPlayerPopup::addCornerFrames() {
    auto s = m_mainLayer->getContentSize();
    auto addBlock = [&](float x, float y, float w, float h) {
        auto blk = CCLayerColor::create(ccc4(kCornerBlue.r, kCornerBlue.g, kCornerBlue.b, 255), w, h);
        blk->setPosition({ x, y });
        m_mainLayer->addChild(blk, 4);
    };
    // Stepped blue pixel-art corner accents
    // Top-left
    addBlock(6, s.height - 20, 14, 14);
    addBlock(20, s.height - 14, 12, 8);
    addBlock(6, s.height - 32, 8, 12);
    // Top-right
    addBlock(s.width - 20, s.height - 20, 14, 14);
    addBlock(s.width - 32, s.height - 14, 12, 8);
    addBlock(s.width - 14, s.height - 32, 8, 12);
    // Bottom-left
    addBlock(6, 6, 14, 14);
    addBlock(20, 6, 12, 8);
    addBlock(6, 20, 8, 12);
    // Bottom-right
    addBlock(s.width - 20, 6, 14, 14);
    addBlock(s.width - 32, 6, 12, 8);
    addBlock(s.width - 14, 20, 8, 12);
}

void EditPlayerPopup::buildGamemodeRow() {
    auto s = m_mainLayer->getContentSize();
    float startX = 48.f;
    float gap = (s.width - 96.f) / 7.f;
    float y = s.height - 76.f;

    m_modeBgs.clear();
    for (int i = 0; i < 8; ++i) {
        auto holder = CCNode::create();
        holder->setContentSize({ 42.f, 42.f });

        auto disc = makeCircleDisc(20.f, kGrayIdle);
        disc->setPosition({ 21.f, 21.f });
        holder->addChild(disc, 0);
        m_modeBgs.push_back(disc);

        auto icon = CCSprite::createWithSpriteFrameName(kModeFrames[i]);
        if (icon) {
            icon->setScale(0.72f);
            icon->setPosition({ 21.f, 21.f });
            holder->addChild(icon, 1);
        } else {
            auto lbl = CCLabelBMFont::create(kModeLabels[i], "bigFont.fnt");
            lbl->setScale(0.28f);
            lbl->setPosition({ 21.f, 21.f });
            holder->addChild(lbl, 1);
        }

        auto btn = CCMenuItemSpriteExtra::create(holder, this, menu_selector(EditPlayerPopup::onSelectMode));
        btn->setTag(i);
        btn->setPosition({ startX + i * gap, y });
        m_buttonMenu->addChild(btn);
    }
}

void EditPlayerPopup::buildSpeedRow() {
    auto s = m_mainLayer->getContentSize();
    float xs[5] = { 76.f, 134.f, 200.f, 282.f, 378.f };
    float y = s.height - 140.f;

    m_speedNodes.clear();
    for (int i = 0; i < 5; ++i) {
        auto chev = makeChevronGroup(i);
        auto container = CCNode::create();
        container->setContentSize({ 62.f, 56.f });
        chev->setPosition({ 31.f, 28.f });
        container->addChild(chev);

        auto btn = CCMenuItemSpriteExtra::create(container, this, menu_selector(EditPlayerPopup::onSelectSpeed));
        btn->setTag(i);
        btn->setPosition({ xs[i], y });
        m_buttonMenu->addChild(btn);
        m_speedNodes.push_back(chev);
    }
}

void EditPlayerPopup::buildToggleRow() {
    auto s = m_mainLayer->getContentSize();
    float startX = 128.f;
    float gap = 54.f;
    float y = 78.f;

    m_toggleBgs.clear();
    for (int i = 0; i < 5; ++i) {
        auto holder = CCNode::create();
        holder->setContentSize({ 46.f, 46.f });

        auto disc = makeCircleDisc(21.f, kGrayIdle);
        disc->setPosition({ 23.f, 23.f });
        holder->addChild(disc, 0);
        m_toggleBgs.push_back(disc);

        auto lbl = CCLabelBMFont::create(kToggleLabels[i], "bigFont.fnt", 44.f, kCCTextAlignmentCenter);
        lbl->setScale(0.24f);
        lbl->setPosition({ 23.f, 23.f });
        lbl->setColor({ 18, 22, 28 });
        holder->addChild(lbl, 1);

        auto btn = CCMenuItemSpriteExtra::create(holder, this, menu_selector(EditPlayerPopup::onToggleFlag));
        btn->setTag(i);
        btn->setPosition({ startX + i * gap, y });
        m_buttonMenu->addChild(btn);
    }
}

void EditPlayerPopup::refreshVisuals() {
    auto& st = omnimenu::getEditState();

    for (size_t i = 0; i < m_modeBgs.size(); ++i) {
        m_modeBgs[i]->setColor(static_cast<int>(st.mode) == static_cast<int>(i) ? kCyanActive : kGrayIdle);
    }

    for (size_t i = 0; i < m_speedNodes.size(); ++i) {
        bool selected = (st.speedIndex == static_cast<int>(i));
        m_speedNodes[i]->setScale(selected ? 1.16f : 0.94f);
    }

    bool flags[5] = {
        st.platformer,
        st.mini,
        st.upsideDown,
        st.reversed,
        st.bypassPortals
    };
    for (size_t i = 0; i < m_toggleBgs.size(); ++i) {
        m_toggleBgs[i]->setColor(flags[i] ? kCyanActive : kGrayIdle);
    }
}

void EditPlayerPopup::applyToActivePlayer() {
    auto pl = PlayLayer::get();
    if (!pl || !pl->m_player1) return;

    auto& st = omnimenu::getEditState();
    auto p1 = pl->m_player1;

    auto applyMode = [&](PlayerObject* p) {
        if (!p) return;
        p->toggleFlyMode(st.mode == omnimenu::Gamemode::Ship, false);
        p->toggleRollMode(st.mode == omnimenu::Gamemode::Ball, false);
        p->toggleBirdMode(st.mode == omnimenu::Gamemode::UFO, false);
        p->toggleDartMode(st.mode == omnimenu::Gamemode::Wave, false);
        p->toggleRobotMode(st.mode == omnimenu::Gamemode::Robot, false);
        p->toggleSpiderMode(st.mode == omnimenu::Gamemode::Spider, false);
        p->toggleSwingMode(st.mode == omnimenu::Gamemode::Swing, false);

        p->togglePlatformerMode(st.platformer);
        p->togglePlayerScale(st.mini, false);
        if (p->m_isUpsideDown != st.upsideDown) {
            p->flipGravity(st.upsideDown, false);
        }
        p->updateTimeMod(kSpeedMultipliers[st.speedIndex], false);
    };

    applyMode(p1);
    if (pl->m_player2 && pl->m_gameState.m_isDualMode) {
        applyMode(pl->m_player2);
    }

    omnimenu::setEnabled("phys.force_platformer", st.platformer);
    omnimenu::setEnabled("player.force_mini", st.mini);
    omnimenu::setEnabled("player.force_upside_down", st.upsideDown);
    omnimenu::setEnabled("phys.reverse_dir", st.reversed);
    omnimenu::setEnabled("phys.toggle_portals", st.bypassPortals);
    omnimenu::setFloat("phys.speed_value", kSpeedMultipliers[st.speedIndex]);
}

void EditPlayerPopup::onSelectMode(CCObject* sender) {
    omnimenu::getEditState().mode = static_cast<omnimenu::Gamemode>(sender->getTag());
    refreshVisuals();
}

void EditPlayerPopup::onSelectSpeed(CCObject* sender) {
    omnimenu::getEditState().speedIndex = sender->getTag();
    refreshVisuals();
}

void EditPlayerPopup::onToggleFlag(CCObject* sender) {
    auto& st = omnimenu::getEditState();
    switch (sender->getTag()) {
        case 0: st.platformer = !st.platformer; break;
        case 1: st.mini = !st.mini; break;
        case 2: st.upsideDown = !st.upsideDown; break;
        case 3: st.reversed = !st.reversed; break;
        case 4: st.bypassPortals = !st.bypassPortals; break;
    }
    refreshVisuals();
}

void EditPlayerPopup::onConfirm(CCObject*) {
    applyToActivePlayer();
    this->onClose(nullptr);
}
