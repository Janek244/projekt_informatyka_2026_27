#pragma once
#include <SFML/Graphics.hpp>


class Kula {
    private:
        sf::CircleShape circle;
        sf::Vector2f speed;
        float radius = circle.getRadius();
    public:
        float getRadius() const { return circle.getRadius(); }
        void update(float dt, sf::Vector2u rozmiarOkna);
        void draw(sf::RenderWindow& window) const;
        Kula(float radius, sf::Color kolor, sf::Vector2f startSpeed, sf::Vector2f startPosition);
};

class Game {
    private:
        void processEvents();
        void update(float dt);
        void render();

        static constexpr unsigned int SZEROKOSC = 800;
        static constexpr unsigned int WYSOKOSC = 800;
        static constexpr unsigned int FPS = 60;

        sf::Color kolorTla = sf::Color::Cyan;

        static constexpr const char* TITLE = "Gra";

        sf::RenderWindow window;
        sf::Clock clock;

        Kula kula;
    public:
        Game();
        void run();
};