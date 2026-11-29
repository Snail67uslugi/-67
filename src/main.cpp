#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <cmath>

using namespace geode::prelude;

class $modify(SquareWavePlayer, PlayerObject) {
    struct Fields {
        float m_dist = 0.0f;
        bool m_vertical = false;
        bool m_holding = false;
        bool m_prevHolding = false;
    };

    void pushButton(PlayerButton button) {
        PlayerObject::pushButton(button);
        if (button == PlayerButton::Jump) {
            m_fields->m_holding = true;
        }
    }

    void releaseButton(PlayerButton button) {
        PlayerObject::releaseButton(button);
        if (button == PlayerButton::Jump) {
            m_fields->m_holding = false;
        }
    }

    void update(float dt) {
        if (!m_isDart) {
            PlayerObject::update(dt);
            return;
        }

        CCPoint oldPos = this->getPosition();
        PlayerObject::update(dt);
        CCPoint curPos = this->getPosition();

        float speed = std::abs(curPos.x - oldPos.x);
        if (speed <= 0.0001f) return;

        float step = 30.0f;

        if (m_fields->m_holding != m_fields->m_prevHolding) {
            m_fields->m_vertical = true;
            m_fields->m_dist = 0.0f;
            m_fields->m_prevHolding = m_fields->m_holding;
        }

        m_fields->m_dist += speed;
        if (m_fields->m_dist >= step) {
            m_fields->m_dist = 0.0f;
            m_fields->m_vertical = !m_fields->m_vertical;
        }

        float dirY = m_fields->m_holding ? (m_isUpsideDown ? -1.0f : 1.0f) : (m_isUpsideDown ? 1.0f : -1.0f);
        CCPoint nextPos = oldPos;

        if (m_fields->m_vertical) {
            nextPos.x = oldPos.x;
            nextPos.y = oldPos.y + speed * dirY;
            this->setRotation(dirY > 0.0f ? -90.0f : 90.0f);
        } else {
            nextPos.x = oldPos.x + speed;
            nextPos.y = oldPos.y;
            this->setRotation(0.0f);
        }

        this->setPosition(nextPos);
        if (m_waveTrail) {
            m_waveTrail->addPoint(nextPos);
        }
    }
};
