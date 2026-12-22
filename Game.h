#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Cart.h"
#include "Pendulum.hpp"
#include "Collectible.hpp"
#include "Hud.hpp"
#include "MenuScreen.hpp"
#include "GameOverScreen.hpp"
#include "ScreenScores.hpp"
#include "config.h"

enum class GameState { Menu, Scores, Playing, Gameover };

class Game {
    private:
        int score = 0;
        float playTime = 0;
        bool savedScore = false;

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
        static constexpr const char* PLIK_WYNIKOW = "wyniki.txt";
        static constexpr unsigned int MAX_PUNKTOW = 3;
        static constexpr float CZAS_POJAWIANIA = 2.f;


        sf::Vector2f startPosition = {SZEROKOSC / 2.f, WYSOKOSC - 100.f};
        
        sf::Font mainFont;
        
        sf::RenderWindow window;
        sf::Clock clock;

        GameState stan = GameState::Menu;

        ScoreManager scoreManager;

        Cart cart;
        Pendulum pendulum;

        std::vector<std::unique_ptr<Collectible>> collectibles;
        float spawnTimer = 0.f;

        Hud hud;
        MenuScreen menu;
        GameOverScreen gameOver;
        ScreenScores screenScores;
        
        void drawScene();
        void saveScore();
        void spawnCollectible();
    public:
        Game();
        void run();
};