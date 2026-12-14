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

        return true;
    }

    void onEditDec(CCObject*) {
        FLAlertLayer::create(
            "EditDec",
            "Decoration editor is coming soon!",
            "OK"
        )->show();
    }
};
