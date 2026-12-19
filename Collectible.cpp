#include <cmath>
#include "Collectible.hpp"

Collectible::Collectible(float radius, sf::Color color, float pendulumLength, int WIDTH, int HEIGHT) :
    circle(radius),
    randX(50.f + radius, WIDTH - radius - 50.f)
{
    circle.setOrigin({radius, radius});
    circle.setFillColor(color);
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