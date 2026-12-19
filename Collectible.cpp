#include <cmath>
#include "Collectible.hpp"
#include "config.h"

Collectible::Collectible(float radius, float pendulumLength, int WIDTH, int HEIGHT) :
    circle(radius),
    randX(100.f + radius, WIDTH - radius - 100.f)
{
    circle.setOrigin({radius, radius});
    circle.setFillColor(KOLOR_PUNKTU);
    circle.setPosition({randX(gen), HEIGHT - 100.f - pendulumLength});
}

void Collectible::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(circle, states);
}

void Collectible::respawn(float windowHeight, float pendulumLength) {
    circle.setPosition({randX(gen), windowHeight - 100.f - pendulumLength});
}

bool Collectible::collides(sf::Vector2f point, float pendulumCircleRadius) {
    float dx = point.x - circle.getPosition().x;
    float dy = point.y - circle.getPosition().y;
    float d = std::sqrt(dx*dx + dy*dy);
    if (d < circle.getRadius() + pendulumCircleRadius) {
        return true;
    } else { return false; }
}