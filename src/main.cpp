
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

// Main menu entrance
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

// Pause menu entrance
class $modify(TorturePauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto sprite = ButtonSprite::create("TORTURE ROOM");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(TorturePauseLayer::onTortureRoom)
        );

        auto menu = CCMenu::create();
        menu->addChild(button);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({
            winSize.width / 2.f,
            winSize.height - 75.f
        });

        menu->setID("torture-room-pause-menu"_spr);
        this->addChild(menu, 100);
    }

    void onTortureRoom(CCObject*) {
        FLAlertLayer::create(
            "TORTURE ROOM",
            "Your icon's room is under construction!",
            "OK"
        )->show();
    }
};
