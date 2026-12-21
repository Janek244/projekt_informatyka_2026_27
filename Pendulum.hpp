#pragma once
#include <SFML/Graphics.hpp>

class Pendulum : public sf::Drawable {
    private:
        float p_length; // dlugosc ramienia
        float p_width = 10.f; // szerokosc ramienia
        float r_circle = 20.f; // promien okregu na koncu ramienia
        float theta = 0; // kat przechylu wahadla w rad
        float omega = 0.f; // predkosc katowa
        float epsilon = 0.f; // przyspieszenie katowe
        float g = 400.f; // grawitacja
        float b = 0.7f; // wspolczynnik tlumienia
        
        static constexpr float KAT_UPADKU = 3.14159265f / 2.f; 

        sf::RectangleShape ramieWahadla;
        sf::CircleShape kulaKoncaWahadla;
        
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    public:
        Pendulum(float length, sf::Vector2f startPosition);
        void update(float dt, sf::Vector2f cartPivot, float cartAcceleration);
        bool hasFallen() const;
        void setTheta(float kat) { theta = kat; }
        sf::Vector2f getCirclePosition() const { return kulaKoncaWahadla.getPosition(); }
        float getCircleRadius() const { return kulaKoncaWahadla.getRadius(); }
        float getPendulumLength() const { return p_length; }
        float getTheta() const { return theta; }
        void restart();
};