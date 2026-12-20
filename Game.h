#pragma once
#include <SFML/Graphics.hpp>
#include "Cart.h"
#include "Pendulum.hpp"
#include "Collectible.hpp"
#include "Hud.hpp"
#include "MenuScreen.hpp"
#include "GameOverScreen.hpp"

enum class GameState { Menu, Scores, Playing, Gameover };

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
        static constexpr const char* TITLE = "Pendulum Game";

        sf::Vector2f startPosition = {SZEROKOSC / 2.f, WYSOKOSC - 100.f};
        
        sf::Font mainFont;
        
        sf::RenderWindow window;
        sf::Clock clock;

        GameState stan = GameState::Menu;

        Cart cart;
        Pendulum pendulum;
        Collectible collectibleCircle;
        Hud hud;
        MenuScreen menu;
        GameOverScreen gameOver;
    public:
        Game();
        void run();
        void drawScene();
};