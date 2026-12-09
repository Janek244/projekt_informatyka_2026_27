#pragma once

#include <SFML/Graphics.hpp>

class Cart {
    private:
        float acceleration = 0.f;
        sf::Vector2f pivot;
        sf::RectangleShape shape;
        sf::Vector2f speed;

        static constexpr float MAX_ACC = 1500.f;
        static constexpr float FRICTION = 3.f;
    public:
        Cart(sf::Vector2f startPosition, sf::Vector2f size);
        void handleInput();
        void update(float dt, float szerokoscOkna);
        void draw(sf::RenderWindow& window) const;
        float getAcceleration() const { return acceleration; };
};