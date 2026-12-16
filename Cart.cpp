#include "Cart.h"

Cart::Cart(sf::Vector2f startPosition, sf::Vector2f size)
    : shape(size) {
        shape.setFillColor(sf::Color(60, 60, 60));
        shape.setOrigin({size.x / 2, size.y / 2});
        shape.setPosition(startPosition);
    }

void Cart::handleInput() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        acceleration = -MAX_ACC;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        acceleration = MAX_ACC;
    }
    else {
        acceleration = 0;
    }
}

void Cart::update(float dt, float szerokoscOkna) {
    speed.x = speed.x + acceleration * dt;
    speed.x = speed.x - FRICTION * speed.x * dt;
    shape.setPosition({shape.getPosition().x + speed.x * dt, shape.getPosition().y});

    if (shape.getPosition().x + shape.getSize().x / 2 > szerokoscOkna) {
        shape.setPosition({szerokoscOkna - shape.getSize().x / 2, shape.getPosition().y});
        speed.x = 0.f;
    }
    else if (shape.getPosition().x - shape.getSize().x / 2 < 0) {
        shape.setPosition({shape.getSize().x / 2, shape.getPosition().y});
        speed.x = 0.f;
    }
    pivot = {shape.getPosition().x, shape.getPosition().y};
}

void Cart::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(shape, states);
}