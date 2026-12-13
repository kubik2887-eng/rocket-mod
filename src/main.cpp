#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(RocketPlayLayer, PlayLayer) {
    struct Fields {
        int m_rockets = 5;
        CCLabelBMFont* m_ammoLabel = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto invBg = CCLayerColor::create({0, 0, 0, 150}, 115.f, 45.f);
        invBg->setPosition({winSize.width - 125.f, winSize.height - 65.f});
        this->addChild(invBg, 100);

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        invBg->addChild(menu);

        auto rocketSprite = CCSprite::createWithSpriteFrameName("gj_fireball_01_001.png");
        if (!rocketSprite) {
            rocketSprite = CCSprite::createWithSpriteFrameName("edit_eFireballBtn_001.png");
        }
        rocketSprite->setScale(0.85f);

        auto fireBtn = CCMenuItemSpriteExtra::create(
            rocketSprite,
            this,
            menu_selector(RocketPlayLayer::onFireRocket)
        );
        fireBtn->setPosition({28.f, 22.5f});
        menu->addChild(fireBtn);

        m_fields->m_ammoLabel = CCLabelBMFont::create("x5", "bigFont.fnt");
        m_fields->m_ammoLabel->setScale(0.55f);
        m_fields->m_ammoLabel->setPosition({78.f, 22.5f});
        invBg->addChild(m_fields->m_ammoLabel);

        return true;
    }

    void onFireRocket(CCObject* sender) {
        if (m_fields->m_rockets <= 0) {
            FMODAudioEngine::sharedEngine()->playEffect("denied_01.ogg");
            return;
        }

        m_fields->m_rockets--;
        m_fields->m_ammoLabel->setString(fmt::format("x{}", m_fields->m_rockets).c_str());

        FMODAudioEngine::sharedEngine()->playEffect("explode_11.ogg");

        auto rocket = CCSprite::createWithSpriteFrameName("gj_fireball_01_001.png");
        if (!rocket) {
            rocket = CCSprite::createWithSpriteFrameName("d_ball_01_001.png");
        }
        
        auto playerPos = m_player1->getPosition();
        rocket->setPosition({playerPos.x + 25.f, playerPos.y});
        rocket->setScale(1.1f);
        
        m_objectLayer->addChild(rocket, 50);

        auto moveAction = CCMoveBy::create(0.6f, {400.f, 0.f});
        auto explodeFunc = CCCallFuncN::create(this, callfuncN_selector(RocketPlayLayer::onRocketHit));
        auto removeAction = CCRemoveSelf::create();

        rocket->runAction(CCSequence::create(moveAction, explodeFunc, removeAction, nullptr));
    }

    void onRocketHit(CCNode* sender) {
        FMODAudioEngine::sharedEngine()->playEffect("explode_11.ogg");
        auto particles = CCParticleExplosion::create();
        particles->setPosition(sender->getPosition());
        particles->setScale(0.5f);
        particles->setAutoRemoveOnFinish(true);
        m_objectLayer->addChild(particles, 51);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->m_rockets = 5;
        if (m_fields->m_ammoLabel) {
            m_fields->m_ammoLabel->setString("x5");
        }
    }
};
