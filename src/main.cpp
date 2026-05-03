#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/CCScheduler.hpp>

using namespace geode::prelude;

static float currentSpeed = 1.0f;
static CCLabelBMFont* speedLabel = nullptr;

static bool isEnabled() {
    return Mod::get()->getSettingValue<bool>("modenabled");
}

// ---------------- SAFE SPEED CONTROL ----------------

class $modify(MyScheduler, CCScheduler) {
public:
    void update(float dt) {
        CCScheduler::update(dt * currentSpeed);
    }
};

// ---------------- INPUT ----------------

class $modify(MyBase, GJBaseGameLayer) {
public:

    void handleButton(bool hold, int button, bool player1) {
        GJBaseGameLayer::handleButton(hold, button, player1);

        if (!isEnabled()) return;

        if (button == 1 && hold) {
            currentSpeed = std::min(currentSpeed + 0.01f, 3.0f);

            if (speedLabel) {
                char buf[32];
                sprintf(buf, "Speed: %.2f", currentSpeed);
                speedLabel->setString(buf);
            }
        }
    }
};

// ---------------- PLAYLAYER ----------------

class $modify(MyPlayLayer, PlayLayer) {
public:

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        currentSpeed = 1.0f;

        if (!isEnabled()) return true;

        speedLabel = CCLabelBMFont::create("Speed: 1.00", "bigFont.fnt");
        speedLabel->setScale(0.4f);
        speedLabel->setAnchorPoint({0, 0});
        speedLabel->setPosition({10, 10});
        this->addChild(speedLabel, 9999);

        return true;
    }

    void resetSpeed() {
        currentSpeed = 1.0f;

        if (speedLabel)
            speedLabel->setString("Speed: 1.00");
    }
};

// ---------------- DEATH RESET ----------------

class $modify(MyDeathReset, PlayLayer) {
public:
    void destroyPlayer(PlayerObject* player, GameObject* obj) {
        PlayLayer::destroyPlayer(player, obj);

        if (!isEnabled()) return;

        currentSpeed = 1.0f;

        if (speedLabel)
            speedLabel->setString("Speed: 1.00");
    }
};