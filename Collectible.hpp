#include <SFML/Graphics.hpp>
#include <random>

class Collectible : public sf::Drawable {
    private:
        sf::CircleShape circle;
        void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
        std::mt19937 gen{std::random_device{}()}; // utworzenie ziarna
        std::uniform_real_distribution<float> randX; // funkcja losujaca liczby typu float
    public:
        Collectible(float radius, sf::Color color, float pendulumHeight, int WIDTH, int HEIGHT);
        bool collides(sf::Vector2f point, float pendulumCircleRadius);
        void respawn(float windowHeight, float pendulumLength);
};