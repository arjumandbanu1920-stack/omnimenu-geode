#include "ModMenuPopup.hpp"
#include "EditPlayerPopup.hpp"
#include "Config.hpp"
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemToggler.hpp>

using namespace geode::prelude;

ModMenuPopup* ModMenuPopup::create() {
    auto ret = new ModMenuPopup();
    if (ret && ret->initAnchored(480.f, 290.f, "", "GJ_square01.png")) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool ModMenuPopup::setup() {
    this->setID("omnimenu-popup"_spr);
    auto s = m_mainLayer->getContentSize();

    if (m_bgSprite) {
        m_bgSprite->setColor({ 30, 35, 48 });
    }

    auto title = CCLabelBMFont::create("OMNIMENU (84 FEATURES)", "bigFont.fnt");
    title->setScale(0.55f);
    title->setPosition({ s.width * 0.5f, s.height - 22.f });
    m_mainLayer->addChild(title, 5);

    auto subtitle = CCLabelBMFont::create("Jade Lite Co-op Safe", "goldFont.fnt");
    subtitle->setScale(0.32f);
    subtitle->setPosition({ s.width * 0.5f, s.height - 37.f });
    m_mainLayer->addChild(subtitle, 5);

    // Top-right button to open the Edit Player Gamemode Switcher immediately
    auto editSpr = ButtonSprite::create("Edit Player", "goldFont.fnt", "GJ_button_05.png", 0.55f);
    editSpr->setScale(0.72f);
    auto editBtn = CCMenuItemSpriteExtra::create(editSpr, this, menu_selector(ModMenuPopup::onOpenEditPlayer));
    editBtn->setPosition({ s.width - 62.f, s.height - 26.f });
    m_buttonMenu->addChild(editBtn);

    // Bottom reset button
    auto resetSpr = ButtonSprite::create("Reset All", "goldFont.fnt", "GJ_button_06.png", 0.5f);
    resetSpr->setScale(0.62f);
    auto resetBtn = CCMenuItemSpriteExtra::create(resetSpr, this, menu_selector(ModMenuPopup::onResetAll));
    resetBtn->setPosition({ 58.f, 20.f });
    m_buttonMenu->addChild(resetBtn);

    m_countLabel = CCLabelBMFont::create("84 / 84 features", "chatFont.fnt");
    m_countLabel->setScale(0.62f);
    m_countLabel->setPosition({ s.width - 68.f, 20.f });
    m_mainLayer->addChild(m_countLabel, 5);

    buildCategoryBar();

    m_scroll = ScrollLayer::create({ s.width - 36.f, 182.f });
    m_scroll->setPosition({ 18.f, 40.f });
    m_mainLayer->addChild(m_scroll, 3);

    rebuildFeatureList();
    return true;
}

void ModMenuPopup::buildCategoryBar() {
    auto s = m_mainLayer->getContentSize();
    auto const& cats = omnimenu::getCategories();
    float startX = 40.f;
    float step = (s.width - 80.f) / static_cast<float>(cats.size() - 1);

    for (size_t i = 0; i < cats.size(); ++i) {
        auto spr = ButtonSprite::create(cats[i].c_str(), "goldFont.fnt", "GJ_button_04.png", 0.45f);
        spr->setScale(0.62f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ModMenuPopup::onCategory));
        btn->setTag(static_cast<int>(i));
        btn->setPosition({ startX + i * step, s.height - 56.f });
        m_buttonMenu->addChild(btn);
    }
}

void ModMenuPopup::rebuildFeatureList() {
    if (!m_scroll) return;
    auto content = m_scroll->m_contentLayer;
    content->removeAllChildren();

    auto const& all = omnimenu::getFeatures();
    std::vector<size_t> shown;
    for (size_t i = 0; i < all.size(); ++i) {
        if (m_activeCategory == "All" || m_activeCategory == all[i].category) {
            shown.push_back(i);
        }
    }

    float rowH = 26.f;
    float totalH = std::max(182.f, rowH * static_cast<float>(shown.size()) + 8.f);
    content->setContentSize({ m_scroll->getContentWidth(), totalH });

    auto menu = CCMenu::create();
    menu->setPosition({ 0.f, 0.f });
    content->addChild(menu);

    for (size_t idx = 0; idx < shown.size(); ++idx) {
        size_t fIndex = shown[idx];
        auto const& f = all[fIndex];
        float y = totalH - 18.f - idx * rowH;

        bool active = omnimenu::isEnabled(f.id);

        auto toggler = CCMenuItemToggler::createWithStandardSprites(
            this,
            menu_selector(ModMenuPopup::onToggleFeature),
            0.62f
        );
        toggler->setTag(static_cast<int>(fIndex));
        toggler->toggle(active);
        toggler->setPosition({ 20.f, y });
        menu->addChild(toggler);

        auto nameLbl = CCLabelBMFont::create(f.name, "bigFont.fnt");
        nameLbl->setAnchorPoint({ 0.f, 0.5f });
        nameLbl->setScale(0.36f);
        nameLbl->setColor(active ? ccColor3B{ 82, 238, 238 } : ccColor3B{ 235, 240, 245 });
        nameLbl->setPosition({ 42.f, y + 4.f });
        content->addChild(nameLbl);

        auto descLbl = CCLabelBMFont::create(f.description, "chatFont.fnt");
        descLbl->setAnchorPoint({ 0.f, 0.5f });
        descLbl->setScale(0.46f);
        descLbl->setColor({ 168, 178, 195 });
        descLbl->setPosition({ 42.f, y - 6.f });
        content->addChild(descLbl);

        auto catLbl = CCLabelBMFont::create(f.category, "goldFont.fnt");
        catLbl->setAnchorPoint({ 1.f, 0.5f });
        catLbl->setScale(0.28f);
        catLbl->setPosition({ m_scroll->getContentWidth() - 12.f, y });
        content->addChild(catLbl);
    }

    if (m_countLabel) {
        m_countLabel->setString(fmt::format("{} / {} features", shown.size(), all.size()).c_str());
    }
    m_scroll->moveToTop();
}

void ModMenuPopup::onCategory(CCObject* sender) {
    auto const& cats = omnimenu::getCategories();
    int idx = sender->getTag();
    if (idx >= 0 && idx < static_cast<int>(cats.size())) {
        m_activeCategory = cats[idx];
        rebuildFeatureList();
    }
}

void ModMenuPopup::onToggleFeature(CCObject* sender) {
    auto const& all = omnimenu::getFeatures();
    int idx = sender->getTag();
    if (idx < 0 || idx >= static_cast<int>(all.size())) return;

    auto const& f = all[idx];
    bool next = !omnimenu::isEnabled(f.id);
    omnimenu::setEnabled(f.id, next);
    rebuildFeatureList();
}

void ModMenuPopup::onOpenEditPlayer(CCObject*) {
    if (auto popup = EditPlayerPopup::create()) {
        popup->show();
    }
}

void ModMenuPopup::onResetAll(CCObject*) {
    omnimenu::resetAllDefaults();
    rebuildFeatureList();
}
