#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <string>

using namespace geode::prelude;

class CheatMenu : public CCLayer {
protected:
    bool m_menuOpen = false;

    bool m_noclip = false;
    bool m_speedhack = false;
    bool m_showHitboxes = false;
    bool m_autoRetry = false;

    CCLayerColor* m_background = nullptr;
    CCMenu* m_cheatMenu = nullptr;

    CCLabelBMFont* m_noclipLabel = nullptr;
    CCLabelBMFont* m_speedLabel = nullptr;
    CCLabelBMFont* m_hitboxLabel = nullptr;
    CCLabelBMFont* m_retryLabel = nullptr;

    void updateLabel(
        CCLabelBMFont* label,
        const char* name,
        bool enabled
    ) {
        if (!label)
            return;

        std::string text = std::string(name) +
            (enabled ? "  [ON]" : "  [OFF]");

        label->setString(text.c_str());

        label->setColor(
            enabled
                ? ccc3(255, 210, 65)
                : ccc3(145, 145, 145)
        );
    }

    CCLabelBMFont* createOption(
        const char* name,
        float y,
        SEL_MenuHandler callback
    ) {
        std::string text = std::string(name) + "  [OFF]";

        auto label = CCLabelBMFont::create(
            text.c_str(),
            "bigFont.fnt"
        );

        label->setScale(0.42f);

        auto item = CCMenuItemLabel::create(
            label,
            this,
            callback
        );

        item->setPosition({0.f, y});
        m_cheatMenu->addChild(item);

        return label;
    }

    void openMenu(CCObject*) {
        m_menuOpen = !m_menuOpen;

        if (m_background)
            m_background->setVisible(m_menuOpen);
    }

    void closeMenu(CCObject*) {
        m_menuOpen = false;

        if (m_background)
            m_background->setVisible(false);
    }

    void toggleNoclip(CCObject*) {
        m_noclip = !m_noclip;
        updateLabel(m_noclipLabel, "NOCLIP", m_noclip);
    }

    void toggleSpeed(CCObject*) {
        m_speedhack = !m_speedhack;
        updateLabel(m_speedLabel, "SPEEDHACK", m_speedhack);
    }

    void toggleHitboxes(CCObject*) {
        m_showHitboxes = !m_showHitboxes;
        updateLabel(m_hitboxLabel, "HITBOXES", m_showHitboxes);
    }

    void toggleRetry(CCObject*) {
        m_autoRetry = !m_autoRetry;
        updateLabel(m_retryLabel, "AUTO RETRY", m_autoRetry);
    }

public:
    bool init() {
        if (!CCLayer::init())
            return false;

        auto winSize =
            CCDirector::sharedDirector()->getWinSize();

        // Кнопка открытия меню
        auto openLabel = CCLabelBMFont::create(
            "CHEATS",
            "bigFont.fnt"
        );

        openLabel->setScale(0.38f);
        openLabel->setColor(ccc3(255, 210, 65));

        auto openButton = CCMenuItemLabel::create(
            openLabel,
            this,
            menu_selector(CheatMenu::openMenu)
        );

        auto openMenuButton = CCMenu::create();
        openMenuButton->addChild(openButton);

        openMenuButton->setPosition({
            winSize.width - 55.f,
            winSize.height - 35.f
        });

        addChild(openMenuButton, 100);

        // Основная панель
        m_background = CCLayerColor::create(
            ccc4(0, 0, 0, 235)
        );

        m_background->setContentSize({300.f, 245.f});
        m_background->ignoreAnchorPointForPosition(false);
        m_background->setAnchorPoint({0.5f, 0.5f});

        m_background->setPosition({
            winSize.width / 2.f,
            winSize.height / 2.f
        });

        addChild(m_background, 200);

        // Заголовок
        auto title = CCLabelBMFont::create(
            "QOULD CHEATS",
            "bigFont.fnt"
        );

        title->setScale(0.55f);
        title->setPosition({150.f, 210.f});
        title->setColor(ccc3(255, 205, 55));

        auto shimmer = CCRepeatForever::create(
            CCSequence::create(
                CCTintTo::create(1.0f, 255, 245, 160),
                CCTintTo::create(1.0f, 255, 185, 35),
                nullptr
            )
        );

        title->runAction(shimmer);
        m_background->addChild(title);

        // Золотая линия
        auto line = CCDrawNode::create();

        line->drawSegment(
            {25.f, 185.f},
            {275.f, 185.f},
            1.f,
            {
                180.f / 255.f,
                140.f / 255.f,
                35.f / 255.f,
                180.f / 255.f
            }
        );

        m_background->addChild(line);

        // Переключатели
        m_cheatMenu = CCMenu::create();
        m_cheatMenu->setPosition({150.f, 115.f});

        m_background->addChild(m_cheatMenu);

        m_noclipLabel = createOption(
            "NOCLIP",
            55.f,
            menu_selector(CheatMenu::toggleNoclip)
        );

        m_speedLabel = createOption(
            "SPEEDHACK",
            15.f,
            menu_selector(CheatMenu::toggleSpeed)
        );

        m_hitboxLabel = createOption(
            "HITBOXES",
            -25.f,
            menu_selector(CheatMenu::toggleHitboxes)
        );

        m_retryLabel = createOption(
            "AUTO RETRY",
            -65.f,
            menu_selector(CheatMenu::toggleRetry)
        );

        // Кнопка закрытия
        auto closeLabel = CCLabelBMFont::create(
            "CLOSE",
            "bigFont.fnt"
        );

        closeLabel->setScale(0.4f);
        closeLabel->setColor(ccc3(220, 220, 220));

        auto closeButton = CCMenuItemLabel::create(
            closeLabel,
            this,
            menu_selector(CheatMenu::closeMenu)
        );

        auto closeMenu = CCMenu::create();
        closeMenu->addChild(closeButton);
        closeMenu->setPosition({150.f, 17.f});

        m_background->addChild(closeMenu);

        m_background->setVisible(false);

        return true;
    }

    static CheatMenu* create() {
        auto layer = new CheatMenu();

        if (layer && layer->init()) {
            layer->autorelease();
            return layer;
        }

        CC_SAFE_DELETE(layer);
        return nullptr;
    }
};

// Подключение меню к игровому уровню
class $modify(CheatMenuPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects))
            return false;

        if (auto menu = CheatMenu::create()) {
            this->addChild(menu, 9999);
        }

        return true;
    }
};
