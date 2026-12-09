#include "Game.h"

void Kula::draw(sf::RenderWindow& window) const {
    window.draw(circle);
}

Kula::Kula(float k_radius, sf::Color kolor, sf::Vector2f startSpeed, sf::Vector2f startPosition)
    : circle(k_radius, 30), speed(startSpeed) {
        circle.setFillColor(kolor);
        circle.setPosition(startPosition);
        circle.setOrigin({radius, radius});
};

void Kula::update(float dt, sf::Vector2u rozmiarOkna) {
    circle.setPosition(circle.getPosition() + speed * dt);
    float x = circle.getPosition().x;
    float y = circle.getPosition().y; 

    if (x - radius < 0 || x + radius > rozmiarOkna.x ) { speed.x = -speed.x; }
    if (y - radius < 0 || y + radius > rozmiarOkna.y) { speed.y = -speed.y; }
}

Game::Game() 
: window(sf::VideoMode({SZEROKOSC, WYSOKOSC}), TITLE), kula(15, sf::Color::Blue, {300, 200}, {400, 200}) {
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
    kula.update(dt, {SZEROKOSC, WYSOKOSC});
}

void Game::render() {
    window.clear(kolorTla);

    kula.draw(window);
    
    window.display();

}