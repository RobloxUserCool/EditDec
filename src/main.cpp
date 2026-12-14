
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(EditDecEditorUI, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto label = CCLabelBMFont::create(
            "EditDec",
            "bigFont.fnt"
        );

        auto button = CCMenuItemLabel::create(
            label,
            this,
            menu_selector(EditDecEditorUI::onEditDec)
        );

        auto menu = CCMenu::create();
        menu->addChild(button);

        auto size = CCDirector::sharedDirector()->getWinSize();

        menu->setPosition({
            size.width - 55.f,
            size.height - 45.f
        });

        this->addChild(menu, 1000);

        // Style selection menu
        auto styleMenu = CCMenu::create();

        auto addStyle = [&](const char* name, float y,
                            SEL_MenuHandler callback) {
            auto text = CCLabelBMFont::create(
                name,
                "bigFont.fnt"
            );

            auto item = CCMenuItemLabel::create(
                text,
                this,
                callback
            );

            item->setPosition({0.f, y});
            styleMenu->addChild(item);
        };

        addStyle("GLOW", 55.f,
            menu_selector(EditDecEditorUI::onGlow));

        addStyle("MODERN", 20.f,
            menu_selector(EditDecEditorUI::onModern));

        addStyle("INDUSTRIAL", -15.f,
            menu_selector(EditDecEditorUI::onIndustrial));

        addStyle("FANTASY", -50.f,
            menu_selector(EditDecEditorUI::onFantasy));

        addStyle("CLOSE", -95.f,
            menu_selector(EditDecEditorUI::onCloseMenu));

        styleMenu->setPosition({
            size.width / 2.f,
            size.height / 2.f
        });

        styleMenu->setID("editdec-style-menu"_spr);
        styleMenu->setVisible(false);

        this->addChild(styleMenu, 1001);

        return true;
    }

    void onEditDec(CCObject*) {
        auto menu = this->getChildByID(
            "editdec-style-menu"_spr
        );

        if (menu)
            menu->setVisible(true);
    }

    void onCloseMenu(CCObject*) {
        this->getChildByID(
            "editdec-style-menu"_spr
        )->setVisible(false);
    }

    void selectStyle(const char* message) {
        this->getChildByID(
            "editdec-style-menu"_spr
        )->setVisible(false);

        FLAlertLayer::create(
            "EditDec",
            message,
            "OK"
        )->show();
    }

    void onGlow(CCObject*) {
        selectStyle("Glow style selected!");
    }

    void onModern(CCObject*) {
        selectStyle("Modern style selected!");
    }

    void onIndustrial(CCObject*) {
        selectStyle("Industrial style selected!");
    }

    void onFantasy(CCObject*) {
        selectStyle("Fantasy style selected!");
    }
};
