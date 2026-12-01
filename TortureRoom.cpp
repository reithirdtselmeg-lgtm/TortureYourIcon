#include "TortureRoom.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace geode::prelude;

static float frand(float a, float b) {
	return a + (b - a) * (std::rand() / static_cast<float>(RAND_MAX));
}

static ccColor3B hueColor(float h) {
	h = std::fmod(h, 360.f);
	if (h < 0.f) h += 360.f;
	h /= 60.f;
	int i = static_cast<int>(h);
	float f = h - i, q = 1.f - f, r, g, b;
	switch (i % 6) {
		case 0: r = 1; g = f; b = 0; break;
		case 1: r = q; g = 1; b = 0; break;
		case 2: r = 0; g = 1; b = f; break;
		case 3: r = 0; g = q; b = 1; break;
		case 4: r = f; g = 0; b = 1; break;
		default: r = 1; g = 0; b = q; break;
	}
	return ccc3(static_cast<GLubyte>(r * 255), static_cast<GLubyte>(g * 255), static_cast<GLubyte>(b * 255));
}

static char const* FX_NAMES[8] = {
	"Spin", "Shake", "Squish", "Tickle", "Rainbow", "Flicker", "Bounce", "Zoom"
};

static std::vector<std::string> const& linesFor(int mood) {
	static std::vector<std::string> const lines[6] = {
		{ "hi!", "...hello?", "what's up?", "i like it here." },
		{ "uh... what?", "why are you doing that?", "is this normal?", "huh??" },
		{ "okay, that's enough.", "stop it!", "seriously?!", "hey!!" },
		{ "why me...", "that hurts...", "what did i do?", "please stop..." },
		{ "PLEASE STOP!!", "i'm sorry!! whatever i did!!", "NO NO NO", "help!!" },
		{ "*sob*", "waaaah", "why...", "*sniff*" }
	};
	return lines[mood];
}

static std::vector<std::string> const& comfortLines(int kind) {
	static std::vector<std::string> const lines[4] = {
		{ "oh... that's nice.", "*purr*" },
		{ "...thank you.", "*hug*" },
		{ "that's pretty...", "la la la~" },
		{ "*nom nom*", "tasty!" }
	};
	return lines[kind];
}

TortureRoom* TortureRoom::create() {
	auto ret = new TortureRoom();
	if (ret && ret->initRoom()) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return nullptr;
}

void TortureRoom::open() {
	auto scene = CCDirector::sharedDirector()->getRunningScene();
	if (!scene || scene->getChildByID("torture-room"_spr)) return;
	auto room = TortureRoom::create();
	if (!room) return;
	room->setID("torture-room"_spr);
	scene->addChild(room, 20000);
}

TortureRoom::Mood TortureRoom::moodFor(float s) {
	if (s < 5.f) return Mood::Calm;
	if (s < 25.f) return Mood::Confused;
	if (s < 50.f) return Mood::Annoyed;
	if (s < 72.f) return Mood::Sad;
	if (s < 90.f) return Mood::Desperate;
	return Mood::Crying;
}

bool TortureRoom::initRoom() {
	if (!CCLayerColor::initWithColor(ccc4(22, 26, 44, 255))) return false;

	m_win = CCDirector::sharedDirector()->getWinSize();
	m_base = ccp(m_win.width * 0.32f, m_win.height * 0.45f);

	this->setTouchEnabled(true);
	this->setTouchMode(kCCTouchesOneByOne);
	this->setTouchPriority(-500);
	this->setKeypadEnabled(true);

	// floor
	float floorW = m_win.width * 0.64f;
	auto floor = CCLayerColor::create(ccc4(38, 44, 70, 255), floorW, 100.f);
	this->addChild(floor);
	auto edge = CCLayerColor::create(ccc4(90, 100, 150, 255), floorW, 3.f);
	edge->setPosition(ccp(0.f, 100.f));
	this->addChild(edge);

	// shadow
	auto shadow = CCDrawNode::create();
	shadow->drawDot(ccp(0, 0), 32.f, ccc4f(0.f, 0.f, 0.f, 0.35f));
	shadow->setScaleY(0.25f);
	shadow->setPosition(ccp(m_base.x, 100.f));
	this->addChild(shadow);

	// icon
	auto gm = GameManager::get();
	m_icon = SimplePlayer::create(gm->getPlayerFrame());
	m_col1 = gm->colorForIdx(gm->getPlayerColor());
	m_col2 = gm->colorForIdx(gm->getPlayerColor2());
	m_icon->setColor(m_col1);
	m_icon->setSecondColor(m_col2);
	if (gm->getPlayerGlow()) m_icon->setGlowOutline(gm->colorForIdx(gm->getPlayerGlowColor()));
	else m_icon->disableGlowOutline();
	m_icon->setScale(2.4f);

	m_holder = CCNode::create();
	m_holder->setPosition(m_base);
	m_holder->addChild(m_icon);
	this->addChild(m_holder, 2);

	m_particleLayer = CCNode::create();
	this->addChild(m_particleLayer, 5);

	// title
	auto title = CCLabelBMFont::create("TORTURE ROOM", "goldFont.fnt");
	title->setScale(0.7f);
	title->setPosition(ccp(m_base.x, m_win.height - 22.f));
	this->addChild(title, 3);

	// mood face + name
	m_moodFace = CCLabelBMFont::create(":)", "bigFont.fnt");
	m_moodFace->setScale(0.7f);
	this->addChild(m_moodFace, 6);

	m_moodName = CCLabelBMFont::create("Calm", "bigFont.fnt");
	m_moodName->setScale(0.4f);
	m_moodName->setAnchorPoint(ccp(0.f, 0.5f));
	m_moodName->setPosition(ccp(20.f, 48.f));
	this->addChild(m_moodName, 3);

	// stress bar
	auto barBg = CCLayerColor::create(ccc4(10, 12, 22, 255), 140.f, 10.f);
	barBg->setPosition(ccp(20.f, 28.f));
	this->addChild(barBg, 3);
	m_barFill = CCLayerColor::create(ccc4(80, 220, 120, 255), 1.f, 6.f);
	m_barFill->setPosition(ccp(22.f, 30.f));
	this->addChild(m_barFill, 4);

	// buttons
	auto menu = CCMenu::create();
	menu->setPosition(ccp(0.f, 0.f));
	menu->setTouchPriority(-501);
	this->addChild(menu, 10);

	for (int i = 0; i < FX_COUNT; i++) {
		auto spr = ButtonSprite::create(FX_NAMES[i], 90, true, "bigFont.fnt", "GJ_button_01.png", 28.f, 0.75f);
		auto btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, menu_selector(TortureRoom::onFx));
		btn->setTag(i);
		int col = i % 2, row = i / 2;
		btn->setPosition(ccp(m_win.width - 125.f + col * 78.f, m_win.height - 58.f - row * 40.f));
		menu->addChild(btn);
	}

	auto ult = ButtonSprite::create("ULTIMATE TORTURE", 170, true, "bigFont.fnt", "GJ_button_06.png", 28.f, 0.7f);
	auto ultBtn = CCMenuItemSpriteExtra::create(ult, nullptr, this, menu_selector(TortureRoom::onUltimate));
	ultBtn->setPosition(ccp(m_win.width - 86.f, m_win.height - 226.f));
	menu->addChild(ultBtn);

	auto comf = ButtonSprite::create("Comfort", 170, true, "bigFont.fnt", "GJ_button_02.png", 28.f, 0.7f);
	auto comfBtn = CCMenuItemSpriteExtra::create(comf, nullptr, this, menu_selector(TortureRoom::onComfort));
	comfBtn->setPosition(ccp(m_win.width - 86.f, m_win.height - 268.f));
	menu->addChild(comfBtn);

	auto back = CCMenuItemSpriteExtra::create(
		CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(TortureRoom::onClose)
	);
	back->setPosition(ccp(25.f, m_win.height - 25.f));
	menu->addChild(back);

	// persistent emotional state
	m_stress = std::clamp(Mod::get()->getSavedValue<float>("stress", 0.f), 0.f, 89.f);
	m_mood = moodFor(m_stress);
	setMood(m_mood);

	this->scheduleUpdate();
	return true;
}

void TortureRoom::applyFx(int i) {
	auto& e = m_fx[i];
	float dur = static_cast<float>(Mod::get()->getSettingValue<double>("effect-duration"));
	e.timeLeft = std::min(e.timeLeft + dur, dur * 3.f);
	e.stacks = std::min(e.stacks + 1, 5);
}

void TortureRoom::addStress(float amount) {
	float cap = m_crying ? 90.f : 100.f;
	m_stress = std::clamp(m_stress + amount, 0.f, cap);
}

void TortureRoom::onFx(CCObject* sender) {
	int i = static_cast<CCNode*>(sender)->getTag();
	applyFx(i);
	addStress(6.f);
	refreshMood();
	if (!m_crying && (std::rand() % 2 == 0)) speakMoodLine();
}

void TortureRoom::onUltimate(CCObject*) {
	for (int i = 0; i < FX_COUNT; i++) applyFx(i);
	addStress(35.f);
	refreshMood();
	if (!m_crying) {
		speak("WHAT IS HAPPENING?!");
	}
}

void TortureRoom::onComfort(CCObject*) {
	m_comfortKind = m_comfortNext;
	m_comfortNext = (m_comfortNext + 1) % 4;
	m_comfortT = 2.5f;
	m_spawnT = 0.f;

	static float const relief[4] = { 20.f, 28.f, 16.f, 22.f };
	for (auto& e : m_fx) { e.timeLeft = 0.f; e.stacks = 0; }
	if (m_crying) {
		m_crying = false;
		m_cryT = 0.f;
	}
	m_stress = std::max(0.f, m_stress - relief[m_comfortKind]);
	refreshMood();

	auto& lines = comfortLines(m_comfortKind);
	speak(lines[std::rand() % lines.size()]);
}

void TortureRoom::poke() {
	m_pokeT = 0.35f;
	addStress(2.f);
	refreshMood();
	if (!m_crying && std::rand() % 3 == 0) speakMoodLine();
}

void TortureRoom::refreshMood() {
	if (!m_crying && m_stress >= 90.f) {
		m_crying = true;
		m_cryT = 4.f;
		m_stress = 90.f;
		setMood(Mood::Crying);
		return;
	}
	if (m_crying) return;
	auto nm = moodFor(m_stress);
	if (nm != m_mood) setMood(nm);
}

void TortureRoom::setMood(Mood mood) {
	m_mood = mood;
	static char const* faces[6] = { ":)", "?", ">:(", ":(", "!!", ";-;" };
	static char const* names[6] = { "Calm", "Confused", "Annoyed", "Sad", "Desperate", "Crying" };
	static ccColor3B const colors[6] = {
		{ 120, 255, 150 }, { 255, 240, 120 }, { 255, 150, 90 },
		{ 120, 170, 255 }, { 255, 80, 80 }, { 120, 200, 255 }
	};
	int i = static_cast<int>(mood);
	m_moodFace->setString(faces[i]);
	m_moodFace->setColor(colors[i]);
	m_moodName->setString(names[i]);
	speakMoodLine();
}

void TortureRoom::speakMoodLine() {
	auto& lines = linesFor(static_cast<int>(m_mood));
	speak(lines[std::rand() % lines.size()]);
}

void TortureRoom::speak(std::string const& text, float duration) {
	if (m_bubble) {
		m_bubble->removeFromParent();
		m_bubble = nullptr;
	}
	if (!Mod::get()->getSettingValue<bool>("speech-bubbles")) return;

	auto label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt", 420.f, kCCTextAlignmentCenter);
	label->setScale(0.4f);
	auto size = label->getScaledContentSize();

	auto bg = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(size.width + 24.f, size.height + 20.f));
	bg->setOpacity(210);

	m_bubble = CCNode::create();
	m_bubble->addChild(bg);
	m_bubble->addChild(label);
	m_bubbleT = duration;
	m_bubble->setPosition(ccp(m_base.x, m_base.y + 95.f));
	this->addChild(m_bubble, 7);
}

CCPoint TortureRoom::iconPos(float dx, float dy) {
	return m_holder->getPosition() + ccp(dx, dy);
}

void TortureRoom::spawnLabel(char const* text, ccColor3B color, CCPoint pos, CCPoint vel, float life, float gravity, float scale) {
	auto l = CCLabelBMFont::create(text, "bigFont.fnt");
	l->setColor(color);
	l->setScale(scale);
	l->setPosition(pos);
	m_particleLayer->addChild(l);
	m_particles.push_back({ l, vel, life, life, gravity, scale });
}

void TortureRoom::spawnDrop(CCPoint pos, CCPoint vel, ccColor4F color) {
	auto d = CCDrawNode::create();
	d->drawDot(ccp(0, 0), 3.5f, color);
	d->setPosition(pos);
	m_particleLayer->addChild(d);
	m_particles.push_back({ d, vel, 1.4f, 1.4f, 230.f, 1.f });
}

bool TortureRoom::ccTouchBegan(CCTouch* touch, CCEvent*) {
	auto p = this->convertToNodeSpace(touch->getLocation());
	if (ccpDistance(p, m_holder->getPosition()) < 42.f) poke();
	return true; // swallow everything so the menu underneath can't be hit
}

void TortureRoom::keyBackClicked() {
	this->onClose(nullptr);
}

void TortureRoom::onClose(CCObject*) {
	save();
	this->removeFromParent();
}

void TortureRoom::onExit() {
	save();
	CCLayerColor::onExit();
}

void TortureRoom::save() {
	Mod::get()->setSavedValue<float>("stress", m_stress);
}

void TortureRoom::update(float dt) {
	m_time += dt;
	float t = m_time;

	float rot = 0.f, ox = 0.f, oy = 0.f, sx = 1.f, sy = 1.f;
	bool visible = true;
	bool anyFx = false;

	auto K = [&](int f) { return 1.f + 0.3f * (m_fx[f].stacks - 1); };

	for (int i = 0; i < FX_COUNT; i++) {
		auto& e = m_fx[i];
		if (e.timeLeft > 0.f) {
			e.timeLeft -= dt;
			anyFx = true;
			if (e.timeLeft <= 0.f) { e.timeLeft = 0.f; e.stacks = 0; }
		}
	}
	auto on = [&](int f) { return m_fx[f].timeLeft > 0.f; };

	if (on(FX_SPIN)) m_spin += 540.f * K(FX_SPIN) * dt;
	else {
		m_spin = std::fmod(m_spin, 360.f);
		if (m_spin > 180.f) m_spin -= 360.f;
		m_spin *= (1.f - std::min(1.f, 8.f * dt));
	}
	rot += m_spin;

	if (on(FX_SHAKE)) {
		float k = K(FX_SHAKE);
		ox += frand(-1.f, 1.f) * 8.f * k;
		oy += frand(-1.f, 1.f) * 8.f * k;
	}
	if (on(FX_SQUISH)) {
		float k = K(FX_SQUISH);
		float s = 0.35f * std::sin(t * 7.f * k);
		sx *= 1.f + s;
		sy *= 1.f - s;
	}
	if (on(FX_TICKLE)) {
		float k = K(FX_TICKLE);
		rot += 14.f * k * std::sin(t * 35.f);
		ox += 3.f * std::sin(t * 40.f);
	}
	if (on(FX_FLICKER)) {
		visible = std::fmod(t * 10.f * K(FX_FLICKER), 1.f) < 0.6f;
	}
	if (on(FX_BOUNCE)) {
		oy += std::fabs(std::sin(t * 6.f * K(FX_BOUNCE))) * 45.f;
	}
	if (on(FX_ZOOM)) {
		float p = 1.f + 0.5f * std::sin(t * 3.f * K(FX_ZOOM));
		sx *= p;
		sy *= p;
	}

	if (on(FX_RAINBOW)) {
		m_rainbowOn = true;
		m_icon->setColor(hueColor(t * 240.f));
		m_icon->setSecondColor(hueColor(t * 240.f + 120.f));
	} else if (m_rainbowOn) {
		m_rainbowOn = false;
		m_icon->setColor(m_col1);
		m_icon->setSecondColor(m_col2);
	}

	// mood idle animation
	switch (m_mood) {
		case Mood::Calm: sy *= 1.f + 0.02f * std::sin(t * 2.f); break;
		case Mood::Confused: rot += 9.f * std::sin(t * 1.5f); break;
		case Mood::Annoyed: oy += std::fabs(std::sin(t * 5.f)) * 3.f; break;
		case Mood::Sad: rot -= 10.f; sy *= 0.94f; oy -= 3.f; break;
		case Mood::Desperate: ox += std::sin(t * 50.f) * 2.f; rot += 3.f * std::sin(t * 45.f); break;
		case Mood::Crying: ox += std::sin(t * 30.f) * 1.5f; sy *= 0.95f + 0.03f * std::sin(t * 14.f); rot -= 6.f; break;
	}

	// poke bounce
	if (m_pokeT > 0.f) {
		m_pokeT -= dt;
		float p = std::max(0.f, m_pokeT) / 0.35f;
		oy += std::sin(p * 3.14159f) * 22.f;
		sy *= 1.f - 0.15f * std::sin(p * 3.14159f);
	}

	// comfort animation
	if (m_comfortT > 0.f) {
		m_comfortT -= dt;
		m_spawnT -= dt;
		float prog = 1.f - std::max(0.f, m_comfortT) / 2.5f;
		float p = std::sin(prog * 3.14159f);
		CCPoint head = iconPos(0.f, 30.f);
		bool spawn = m_spawnT <= 0.f;
		if (spawn) m_spawnT = 0.22f;
		switch (m_comfortKind) {
			case 0: // pet
				oy += std::sin(t * 8.f) * 2.f;
				sy *= 1.f + 0.04f * std::sin(t * 10.f);
				if (spawn) spawnLabel("<3", ccc3(255, 110, 170), head + ccp(frand(-18, 18), 0), ccp(frand(-10, 10), 45), 1.2f, 0.f, 0.5f);
				break;
			case 1: // hug
				sx *= 1.f + 0.12f * p;
				sy *= 1.f - 0.10f * p;
				if (spawn) spawnLabel("<3", ccc3(255, 90, 90), head + ccp(frand(-25, 25), 0), ccp(frand(-12, 12), 50), 1.3f, 0.f, 0.55f);
				break;
			case 2: // sing
				rot += 6.f * std::sin(t * 6.f);
				if (spawn) spawnLabel(std::rand() % 2 ? "~" : "*", ccc3(150, 220, 255), head + ccp(frand(-30, 30), 0), ccp(frand(-15, 15), 40), 1.4f, 0.f, 0.6f);
				break;
			default: // snack
				sy *= 1.f + 0.05f * std::sin(t * 18.f);
				if (spawn) spawnLabel("nom", ccc3(255, 210, 120), head + ccp(frand(-15, 15), -10), ccp(frand(-10, 10), 30), 1.0f, 0.f, 0.4f);
				break;
		}
	}

	m_holder->setPosition(ccp(m_base.x + ox, m_base.y + oy));
	m_holder->setRotation(rot);
	m_holder->setScaleX(sx);
	m_holder->setScaleY(sy);
	m_holder->setVisible(visible);

	// mood face follows the icon
	m_moodFace->setPosition(ccp(m_base.x + 48.f, m_base.y + 42.f + std::sin(t * 3.f) * 3.f));

	// crying: tears + short duration
	if (m_crying) {
		m_cryT -= dt;
		m_spawnT -= dt;
		if (m_spawnT <= 0.f && m_comfortT <= 0.f) {
			m_spawnT = 0.1f;
			for (int s = -1; s <= 1; s += 2) {
				spawnDrop(iconPos(s * 14.f, 6.f), ccp(s * frand(10, 35), frand(0, 25)), ccc4f(0.4f, 0.7f, 1.f, 1.f));
			}
		}
		if (m_cryT <= 0.f) {
			m_crying = false;
			m_stress = 62.f;
			refreshMood();
		}
	} else if (m_mood == Mood::Desperate) {
		m_spawnT -= dt;
		if (m_spawnT <= 0.f) {
			m_spawnT = 0.6f;
			spawnDrop(iconPos(frand(-20, 20), 36.f), ccp(frand(-20, 20), 20), ccc4f(0.7f, 0.9f, 1.f, 1.f));
		}
	}

	// particles
	for (auto it = m_particles.begin(); it != m_particles.end();) {
		it->life -= dt;
		if (it->life <= 0.f) {
			it->node->removeFromParent();
			it = m_particles.erase(it);
			continue;
		}
		it->vel.y -= it->gravity * dt;
		it->node->setPosition(it->node->getPosition() + it->vel * dt);
		it->node->setScale(it->baseScale * std::min(1.f, it->life / 0.4f));
		++it;
	}

	// speech bubble timeout
	if (m_bubble) {
		m_bubbleT -= dt;
		if (m_bubbleT <= 0.f) {
			m_bubble->removeFromParent();
			m_bubble = nullptr;
		}
	}

	// stress decay while nothing is happening
	if (!anyFx && !m_crying && m_comfortT <= 0.f) {
		m_stress = std::max(0.f, m_stress - 0.5f * dt);
		refreshMood();
	}

	// idle chatter
	if (Mod::get()->getSettingValue<bool>("idle-chatter") && !m_bubble && !m_crying) {
		m_chatterT -= dt;
		if (m_chatterT <= 0.f) {
			m_chatterT = frand(6.f, 9.f);
			speakMoodLine();
		}
	}

	// stress bar
	float frac = std::clamp(m_stress / 100.f, 0.f, 1.f);
	m_barFill->setContentSize(CCSize(std::max(1.f, 136.f * frac), 6.f));
	m_barFill->setColor(ccc3(
		static_cast<GLubyte>(80 + 175 * frac),
		static_cast<GLubyte>(220 - 160 * frac),
		static_cast<GLubyte>(120 - 50 * frac)
	));

	// periodic save
	m_saveT += dt;
	if (m_saveT > 3.f) {
		m_saveT = 0.f;
		save();
	}
}
