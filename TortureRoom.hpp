#pragma once
#include <Geode/Geode.hpp>
#include <vector>

class TortureRoom : public cocos2d::CCLayerColor {
public:
	static TortureRoom* create();
	// Adds the room on top of whatever scene is currently running.
	static void open();

protected:
	enum class Mood { Calm, Confused, Annoyed, Sad, Desperate, Crying };

	enum Fx : int {
		FX_SPIN, FX_SHAKE, FX_SQUISH, FX_TICKLE,
		FX_RAINBOW, FX_FLICKER, FX_BOUNCE, FX_ZOOM,
		FX_COUNT
	};

	struct Effect {
		float timeLeft = 0.f;
		int stacks = 0;
	};

	struct Particle {
		cocos2d::CCNode* node;
		cocos2d::CCPoint vel;
		float life;
		float maxLife;
		float gravity;
		float baseScale;
	};

	bool initRoom();
	void update(float dt) override;
	bool ccTouchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*) override;
	void keyBackClicked() override;
	void onExit() override;

	void onFx(cocos2d::CCObject* sender);
	void onUltimate(cocos2d::CCObject*);
	void onComfort(cocos2d::CCObject*);
	void onClose(cocos2d::CCObject*);

	void applyFx(int index);
	void addStress(float amount);
	void refreshMood();
	void setMood(Mood mood);
	void speak(std::string const& text, float duration = 2.6f);
	void speakMoodLine();
	void poke();
	void save();

	void spawnLabel(char const* text, cocos2d::ccColor3B color, cocos2d::CCPoint pos, cocos2d::CCPoint vel, float life, float gravity, float scale);
	void spawnDrop(cocos2d::CCPoint pos, cocos2d::CCPoint vel, cocos2d::ccColor4F color);
	cocos2d::CCPoint iconPos(float dx, float dy);

	static Mood moodFor(float stress);

	cocos2d::CCSize m_win;
	cocos2d::CCPoint m_base;
	cocos2d::CCNode* m_holder = nullptr;
	cocos2d::CCNode* m_particleLayer = nullptr;
	cocos2d::CCNode* m_bubble = nullptr;
	cocos2d::CCLabelBMFont* m_moodFace = nullptr;
	cocos2d::CCLabelBMFont* m_moodName = nullptr;
	cocos2d::CCLayerColor* m_barFill = nullptr;
	SimplePlayer* m_icon = nullptr;
	cocos2d::ccColor3B m_col1, m_col2;

	Effect m_fx[FX_COUNT];
	std::vector<Particle> m_particles;

	Mood m_mood = Mood::Calm;
	float m_stress = 0.f;
	float m_time = 0.f;
	float m_spin = 0.f;
	float m_bubbleT = 0.f;
	float m_chatterT = 7.f;
	float m_saveT = 0.f;
	float m_pokeT = 0.f;
	float m_spawnT = 0.f;
	bool m_rainbowOn = false;
	bool m_crying = false;
	float m_cryT = 0.f;
	int m_comfortKind = 0;
	int m_comfortNext = 0;
	float m_comfortT = 0.f;
};
