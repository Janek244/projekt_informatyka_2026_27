#include <SFML/Graphics.hpp>

class Pendulum : public sf::Drawable {
    private:
        float p_length; // dlugosc ramienia
        float p_width = 10.f; // szerokosc ramienia
        float r_circle = 20.f; // promien okregu na koncu ramienia
        float theta = 0; // kat przechylu wahadla w rad
        sf::Color pendulumColor = sf::Color::Yellow;
        sf::RectangleShape ramieWahadla;
        sf::CircleShape kulaKoncaWahadla;
        
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    public:
        Pendulum(float length, sf::Vector2f startPosition);
        void update(float dt, sf::Vector2f cartPivot, float szerokoscOkna);
        void setPosition();
};