#include "Game.h"

Game::Game() 
: window(sf::VideoMode({SZEROKOSC, WYSOKOSC}), TITLE) {
    window.setFramerateLimit(FPS);

} 

void Game::run() {
    while (window.isOpen()) {
        processEvents();

        float dt = clock.restart().asSeconds();
        update(dt);

        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            // jaki klawisz: keyPressed->code;
            if (keyPressed->code == sf::Keyboard::Key::Space) {
                if (kolorTla == sf::Color::Cyan) {
                    kolorTla = sf::Color::Magenta;
                } else {
                    kolorTla = sf::Color::Cyan;
                }
            }
        }
    }
}

void Game::update(float dt) {

}

void Game::render() {
    window.clear(kolorTla);
    // window.draw();
    window.display();

}