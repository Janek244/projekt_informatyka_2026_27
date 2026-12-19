#include "Cart.h"
#include "config.h"
#include <iostream>

Cart::Cart(sf::Vector2f startPosition, sf::Vector2f size)
    : shape(size), startPosition(startPosition) {
        shape.setFillColor(KOLOR_WOZKA);
        shape.setOrigin({size.x / 2, size.y / 2});
        shape.setPosition(startPosition);
    }

void Cart::handleInput() {
    float kierunek = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        kierunek = -1.f;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        kierunek = 1.f;
    }

    // klawisz w przeciwna strone niz ruch wozka -> mocniejsze hamowanie
    if (kierunek * speed.x < 0.f) {
        acceleration = kierunek * BRAKE_ACC;
    }
    else {
        acceleration = kierunek * MAX_ACC;
    }
}

void Cart::update(float dt, float szerokoscOkna) {
    float startSpeed = speed.x;
    speed.x = speed.x + acceleration * dt;
    speed.x = speed.x - FRICTION * speed.x * dt;
    if (speed.x > MAX_SPEED) speed.x = MAX_SPEED;
    if (speed.x < -MAX_SPEED) speed.x = -MAX_SPEED;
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

    float lateSpeed = speed.x;
    acceleration = (lateSpeed - startSpeed) / dt;
    // std::cout << "Speed: " << speed.x << ", Acceleration: " << acceleration << "\n";
}

void Cart::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(shape, states);
}

void Cart::restart() {
    acceleration = 0;
    speed = {0,0};
    shape.setPosition(startPosition);
}