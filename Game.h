#pragma once
#include <SFML/Graphics.hpp>
#include "Cart.h"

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

        Cart cart;
    public:
        Game();
        void run();
};