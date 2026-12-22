#include <cmath>
#include <vector>
#include <fstream>
#include <iostream>

#include "Game.h"
#include "config.h"

Game::Game() :
    mainFont("arial.ttf"),
    window(sf::VideoMode({SZEROKOSC, WYSOKOSC}), TITLE),
    cart({startPosition}, {100, 50}),
    pendulum(350.f, startPosition),
    hud(mainFont),
    menu(mainFont, SZEROKOSC, WYSOKOSC),
    gameOver(mainFont, SZEROKOSC, WYSOKOSC),
    screenScores(mainFont, SZEROKOSC, WYSOKOSC)
{
    window.setFramerateLimit(FPS);

    scoreManager.loadFromFile(PLIK_WYNIKOW);
    screenScores.setScores(scoreManager.getScores(), SZEROKOSC);
} 

void Game::run() {
    while (window.isOpen()) {
        processEvents();

        float dt = clock.restart().asSeconds();

        if (stan == GameState::Playing) { update(dt); }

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
            
            if (stan == GameState::Menu) {
                // Obsluga klawiszy dla menu
                if (keyPressed->code == sf::Keyboard::Key::Up) {
                    menu.moveUp();
                } else if (keyPressed->code == sf::Keyboard::Key::Down) {
                    menu.moveDown();
                }
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    if (menu.getSelected() == 0) {
                        stan = GameState::Playing;
                        restart();
                    } else if (menu.getSelected() == 1) {
                        stan = GameState::Scores;
                    } else {
                        window.close();
                    }
                }
            } else if (stan == GameState::Playing) {
                // Oblsuga klawiszy podczas gry
                if (keyPressed->code == sf::Keyboard::Key::R) {
                    restart();
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    stan = GameState::Menu;
                }
            
                
            } else if (stan == GameState::Scores) {
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    stan = GameState::Menu;
                }
            } else {
                // Oblsuga klawiszy podczas przegranej
                if (keyPressed->code == sf::Keyboard::Key::R) {
                    restart();
                } else if (keyPressed->code == sf::Keyboard::Key::Escape || keyPressed->code == sf::Keyboard::Key::N) {
                    stan = GameState::Menu;
                } else if (keyPressed->code == sf::Keyboard::Key::T) {
                    // TODO Zapis wyniku gry
                    saveScore();
                    stan = GameState::Menu;
                } 
    
            }
        }


        
    }
}

void Game::update(float dt) {
    playTime += dt;
    hud.setPlayTime(static_cast<int>(playTime));

    float kierunek = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) kierunek = -1.f;
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) kierunek = 1.f;
    cart.setDirection(kierunek);

    cart.update(dt, SZEROKOSC);
    pendulum.update(dt, cart.getPivot(), cart.getAcceleration());

    spawnTimer += dt;
    if (spawnTimer >= CZAS_POJAWIANIA && collectibles.size() < MAX_PUNKTOW) {
        spawnCollectible();
        spawnTimer = 0.f;
    }

    for (int i = 0; i < collectibles.size(); i++) {
        if (collectibles[i]->collides(pendulum.getCirclePosition(), pendulum.getCircleRadius())) {
            collectibles.erase(collectibles.begin() + i);
            score++;
            hud.setScore(score);
            break;
        }
    }
    
    if (pendulum.hasFallen()) {
        gameOver.setStats(score, static_cast<int>(playTime));
        stan = GameState::Gameover;
    }
        
}

void Game::render() {
    window.clear(KOLOR_TLA);
    
    switch (stan) {
        case GameState::Menu:
            window.draw(menu);
        
        break;
        case GameState::Playing:
            drawScene();
        
        break;
        case GameState::Gameover:
            drawScene();
            window.draw(gameOver);
        break;
        case GameState::Scores:
            window.draw(screenScores);
        break;
    }
    
    window.display();
}

void Game::restart() {
    cart.restart();
    pendulum.restart();
    collectibles.clear();
    spawnCollectible();
    spawnTimer = 0.f;    
    score = 0;
    playTime = 0;
    hud.setScore(score);
    hud.setPlayTime(playTime);
    stan = GameState::Playing;
    savedScore = false;
}

void Game::drawScene() {
    window.draw(cart);
    window.draw(pendulum);

    for (const auto& punkt : collectibles) {
        window.draw(*punkt);
    }

    window.draw(hud);
}

void Game::saveScore() {
    if (!savedScore) {
        scoreManager.add({score, static_cast<int>(playTime)});
        scoreManager.saveToFile(PLIK_WYNIKOW);
        savedScore = true;
        screenScores.setScores(scoreManager.getScores(), SZEROKOSC);
    }
}

void Game::spawnCollectible() {
    collectibles.push_back(std::make_unique<Collectible>(20.f, DLUGOSC_WAHADLA, SZEROKOSC, WYSOKOSC));
}