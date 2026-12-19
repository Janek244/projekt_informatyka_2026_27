#pragma once
#include <SFML/Graphics.hpp>
#include "Cart.h"
#include "Pendulum.hpp"
#include "Collectible.hpp"

class Game {
    private:
        void processEvents();
        void update(float dt);
        void render();
        void restart();

        static constexpr unsigned int SZEROKOSC = 1600;
        static constexpr unsigned int WYSOKOSC = 800;
        static constexpr unsigned int FPS = 60;

        sf::Vector2f startPosition = {SZEROKOSC / 2.f, WYSOKOSC - 100.f};

        sf::Color kolorTla = sf::Color::Cyan;

        static constexpr const char* TITLE = "Gra";

        sf::RenderWindow window;
        sf::Clock clock;

        Cart cart;
        Pendulum pendulum;
        Collectible collectibleCircle;
    public:
        Game();
        void run();
};