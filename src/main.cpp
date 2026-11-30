#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(TortureMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("top-right-menu");

        if (menu) {
            auto sprite = ButtonSprite::create("TORTURE ROOM");

            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(TortureMenuLayer::onTortureRoom)
            );

            button->setID("torture-room-button"_spr);
            menu->addChild(button);
            menu->updateLayout();
        }

        return true;
    }

    void onTortureRoom(CCObject*) {
        FLAlertLayer::create(
            "TORTURE ROOM",
            "Your icon's room is under construction!",
            "OK"
        )->show();
    }
};
