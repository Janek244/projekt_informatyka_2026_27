#include <SFML/Graphics.hpp>

class Tarcza : public sf::Drawable {
    private:
        sf::CircleShape zewnetrzne;
        sf::CircleShape srodkowe;
        sf::CircleShape wewnetrzne;

        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    public:
        Tarcza(sf::Vector2f srodek);
};

