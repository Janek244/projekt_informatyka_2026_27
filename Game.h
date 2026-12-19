#pragma once
#include <SFML/Graphics.hpp>
#include "Cart.h"
#include "Pendulum.hpp"
#include "Collectible.hpp"
#include "Hud.hpp"

class Game {
    private:
        int score = 0;
        float playTime = 0;

        void processEvents();
        void update(float dt);
        void render();
        void restart();

        // stale
        static constexpr unsigned int SZEROKOSC = 1600;
        static constexpr unsigned int WYSOKOSC = 800;
        static constexpr unsigned int FPS = 60;
        static constexpr float DLUGOSC_WAHADLA = 350.f;
        static constexpr const char* TITLE = "Gra";


        sf::Vector2f startPosition = {SZEROKOSC / 2.f, WYSOKOSC - 100.f};

        sf::Color kolorTla = sf::Color::Cyan;
        
        sf::RenderWindow window;
        sf::Clock clock;

        Cart cart;
        Pendulum pendulum;
        Collectible collectibleCircle;
        Hud hud;
    public:
        Game();
        void run();
};