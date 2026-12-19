#include "Game.h"
#include "config.h"

Game::Game() :
    window(sf::VideoMode({SZEROKOSC, WYSOKOSC}), TITLE),
    cart({startPosition}, {100, 50}),
    pendulum(350.f, startPosition),
    collectibleCircle(20.f, 350.f, SZEROKOSC, WYSOKOSC)
{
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
                score = 0;
                playTime = 0;
                hud.setScore(score);
                hud.setPlayTime(playTime);
            }
        }
    }
}

void Game::update(float dt) {
    playTime += dt;
    hud.setPlayTime(static_cast<int>(playTime));

    cart.handleInput();
    cart.update(dt, SZEROKOSC);
    pendulum.update(dt, cart.getPivot(), cart.getAcceleration());

    if (collectibleCircle.collides(pendulum.getCirclePosition(), pendulum.getCircleRadius())) {
        collectibleCircle.respawn(WYSOKOSC, pendulum.getPendulumLength());
        score++;
        hud.setScore(score);
    }
}

void Game::render() {
    window.clear(KOLOR_TLA);

    window.draw(cart);
    window.draw(pendulum);
    window.draw(collectibleCircle);
    window.draw(hud);
    
    window.display();
}

void Game::restart() {
    cart.restart();
    pendulum.restart();
    collectibleCircle.respawn(WYSOKOSC, pendulum.getPendulumLength());
}