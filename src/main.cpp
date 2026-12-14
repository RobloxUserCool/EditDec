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

        addStyle("OUTLINES", 55.f,
            menu_selector(EditDecEditorUI::onOutlines));

        addStyle("GLOW", 20.f,
            menu_selector(EditDecEditorUI::onGlow));

        addStyle("MODERN", -15.f,
            menu_selector(EditDecEditorUI::onModern));

        addStyle("INDUSTRIAL", -50.f,
            menu_selector(EditDecEditorUI::onIndustrial));

        addStyle("FANTASY", -85.f,
            menu_selector(EditDecEditorUI::onFantasy));

        addStyle("CLOSE", -120.f,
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
        auto menu = this->getChildByID(
            "editdec-style-menu"_spr
        );

        if (menu)
            menu->setVisible(false);
    }

    void onOutlines(CCObject*) {
        auto selected = this->getSelectedObjects();

        if (!selected || selected->count() == 0) {
            FLAlertLayer::create(
                "EditDec",
                "Select some blocks first!",
                "OK"
            )->show();

            return;
        }

        this->createOutlines(selected);

        this->getChildByID(
            "editdec-style-menu"_spr
        )->setVisible(false);

        FLAlertLayer::create(
            "EditDec",
            "Outline generation applied!",
            "OK"
        )->show();
    }

    void showComingSoon() {
        this->getChildByID(
            "editdec-style-menu"_spr
        )->setVisible(false);

        FLAlertLayer::create(
            "EditDec",
            "This style is still in development.",
            "OK"
        )->show();
    }

    void onGlow(CCObject*) {
        showComingSoon();
    }

    void onModern(CCObject*) {
        showComingSoon();
    }

    void onIndustrial(CCObject*) {
        showComingSoon();
    }

    void onFantasy(CCObject*) {
        showComingSoon();
    }
};
