#include <cmath>
#include "config.h"
#include "Pendulum.hpp"

Pendulum::Pendulum(float length, sf::Vector2f startPosition) :
    p_length(length),
    ramieWahadla({p_width, p_length}),
    kulaKoncaWahadla(r_circle) 
{
    ramieWahadla.setOrigin({p_width / 2.f, p_length});
    ramieWahadla.setFillColor(KOLOR_WAHADLA);
    ramieWahadla.setPosition(startPosition);

    kulaKoncaWahadla.setFillColor(KOLOR_KULI);
    kulaKoncaWahadla.setOrigin({r_circle, r_circle});
    kulaKoncaWahadla.setPosition({startPosition.x + length * std::sin(theta), startPosition.y - length * std::cos(theta)});
}

void Pendulum::update(float dt, sf::Vector2f cartPivot, float cartAcceleration) {
    epsilon = (g * std::sin(theta) - cartAcceleration * std::cos(theta)) / p_length  - b * omega;
    omega += epsilon * dt;
    theta += omega * dt;

    ramieWahadla.setPosition(cartPivot);
    ramieWahadla.setRotation(sf::radians(theta));
    kulaKoncaWahadla.setPosition({cartPivot.x + p_length * std::sin(theta), cartPivot.y - p_length * std::cos(theta)});
}

void Pendulum::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(ramieWahadla, states);
    target.draw(kulaKoncaWahadla, states);
}

void Pendulum::restart() {
    theta = 0;
    omega = 0.f;
    epsilon = 0.f;
}

bool Pendulum::hasFallen() const {
    return std::abs(theta) > KAT_UPADKU;
}