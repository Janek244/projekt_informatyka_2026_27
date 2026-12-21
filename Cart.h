#pragma once

#include <SFML/Graphics.hpp>

class Cart : public sf::Drawable {
    private:
        float acceleration = 0.f;
        sf::Vector2f pivot;
        sf::RectangleShape shape;
        sf::Vector2f speed;
        sf::Vector2f startPosition;

        float MAX_ACC = 750.f;
        float FRICTION = 1.5f;
        float BRAKE_ACC = 2500.f;
        float MAX_SPEED = 400.f;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    public:
        Cart(sf::Vector2f startPosition, sf::Vector2f size);
        void setDirection(float kierunek);
        float getSpeed() const { return speed.x; }
        sf::Vector2f getPosition() const { return shape.getPosition(); }
        void update(float dt, float szerokoscOkna);
        float getAcceleration() const { return acceleration; };
        sf::Vector2f getPivot() const { return pivot; }
        void restart();
};