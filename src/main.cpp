#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(EditDecEditorUI, EditorUI) {

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer))
            return false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create(
            "EditDec", "bigFont.fnt"
        );

        auto button = CCMenuItemLabel::create(
            label, this,
            menu_selector(EditDecEditorUI::onEditDec)
        );

        auto mainMenu = CCMenu::create();
        mainMenu->addChild(button);
        mainMenu->setPosition({
            size.width - 55.f,
            size.height - 45.f
        });

        this->addChild(mainMenu, 1000);

        auto menu = CCMenu::create();

        auto addButton = [&](const char* name, float y,
                             SEL_MenuHandler callback) {
            auto text = CCLabelBMFont::create(
                name, "bigFont.fnt"
            );

            auto item = CCMenuItemLabel::create(
                text, this, callback
            );

            item->setPosition({0.f, y});
            menu->addChild(item);
        };

        addButton("OUTLINES", 65.f,
            menu_selector(EditDecEditorUI::onOutlines));

        addButton("GLOW", 25.f,
            menu_selector(EditDecEditorUI::onGlow));

        addButton("MODERN", -15.f,
            menu_selector(EditDecEditorUI::onModern));

        addButton("INDUSTRIAL", -55.f,
            menu_selector(EditDecEditorUI::onIndustrial));

        addButton("FANTASY", -95.f,
            menu_selector(EditDecEditorUI::onFantasy));

        addButton("CLOSE", -140.f,
            menu_selector(EditDecEditorUI::onClose));

        menu->setPosition({
            size.width / 2.f,
            size.height / 2.f
        });

        menu->setID("editdec-menu"_spr);
        menu->setVisible(false);

        this->addChild(menu, 1001);

        return true;
    }

    void onEditDec(CCObject*) {
        if (auto menu = this->getChildByID("editdec-menu"_spr))
            menu->setVisible(true);
    }

    void onClose(CCObject*) {
        if (auto menu = this->getChildByID("editdec-menu"_spr))
            menu->setVisible(false);
    }

    void onOutlines(CCObject*) {
        auto selected = this->getSelectedObjects();

        if (!selected || selected->count() == 0) {
            FLAlertLayer::create(
                "EditDec",
                "Select blocks first!",
                "OK"
            )->show();
            return;
        }

        auto result = this->createOutlines(selected);

        if (auto menu = this->getChildByID("editdec-menu"_spr))
            menu->setVisible(false);

        if (!result || result->count() == 0) {
            FLAlertLayer::create(
                "EditDec",
                "No compatible outlines were generated.",
                "OK"
            )->show();
            return;
        }

        FLAlertLayer::create(
            "EditDec",
            "Outlines generated!",
            "OK"
        )->show();
    }

    void comingSoon() {
        FLAlertLayer::create(
            "EditDec",
            "This style is not implemented yet.",
            "OK"
        )->show();
    }

    void onGlow(CCObject*) {
        comingSoon();
    }

    void onModern(CCObject*) {
        comingSoon();
    }

    void onIndustrial(CCObject*) {
        comingSoon();
    }

    void onFantasy(CCObject*) {
        comingSoon();
    }
};
