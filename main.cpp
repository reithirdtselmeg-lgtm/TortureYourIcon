#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "TortureRoom.hpp"

using namespace geode::prelude;

static CCMenuItemSpriteExtra* makeEntryButton(CCObject* target, SEL_MenuHandler cb) {
	auto label = CCLabelBMFont::create("Torture\nRoom", "bigFont.fnt");
	label->setScale(0.35f);
	auto spr = CircleButtonSprite::create(label, CircleBaseColor::Pink, CircleBaseSize::Medium);
	auto btn = CCMenuItemSpriteExtra::create(spr, nullptr, target, cb);
	btn->setID("torture-room-button"_spr);
	return btn;
}

static void addToMenuOrFallback(CCNode* layer, char const* menuID, CCMenuItemSpriteExtra* btn, CCPoint fallbackPos) {
	if (auto menu = layer->getChildByID(menuID)) {
		menu->addChild(btn);
		menu->updateLayout();
	} else {
		auto menu = CCMenu::create();
		menu->setPosition(fallbackPos);
		menu->addChild(btn);
		layer->addChild(menu);
	}
}

class $modify(TortureMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;
		auto win = CCDirector::sharedDirector()->getWinSize();
		auto btn = makeEntryButton(this, menu_selector(TortureMenuLayer::onTortureRoom));
		addToMenuOrFallback(this, "top-right-menu", btn, ccp(win.width - 30.f, win.height - 100.f));
		return true;
	}

	void onTortureRoom(CCObject*) {
		TortureRoom::open();
	}
};

class $modify(TorturePauseLayer, PauseLayer) {
	void customSetup() {
		PauseLayer::customSetup();
		auto win = CCDirector::sharedDirector()->getWinSize();
		auto btn = makeEntryButton(this, menu_selector(TorturePauseLayer::onTortureRoom));
		addToMenuOrFallback(this, "right-button-menu", btn, ccp(win.width - 40.f, 60.f));
	}

	void onTortureRoom(CCObject*) {
		TortureRoom::open();
	}
};
