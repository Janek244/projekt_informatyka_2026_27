#include "Game.h"

Game::Game() :
    window(sf::VideoMode({SZEROKOSC, WYSOKOSC}), TITLE),
    cart({startPosition}, {100, 50}),
    pendulum(200.f, startPosition) {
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
            if (keyPressed->code == sf::Keyboard::Key::R) {
                restart();
            }
        }
    }
}

void Game::update(float dt) {
    cart.handleInput();
    cart.update(dt, SZEROKOSC);
    pendulum.update(dt, cart.getPivot(), cart.getAcceleration());
}

void Game::render() {
    window.clear(kolorTla);

    window.draw(cart);
    window.draw(pendulum);
    
    window.display();
}

void Game::restart() {
    cart.restart();
    pendulum.restart();
}