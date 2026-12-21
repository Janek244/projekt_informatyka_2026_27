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
    collectibleCircle(20.f, 350.f, SZEROKOSC, WYSOKOSC),
    hud(mainFont),
    menu(mainFont, SZEROKOSC, WYSOKOSC),
    gameOver(mainFont, SZEROKOSC, WYSOKOSC),
    screenScores(mainFont, SZEROKOSC, WYSOKOSC)
{
    window.setFramerateLimit(FPS);

    readScore();
    screenScores.setScores(lastScores, SZEROKOSC);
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

    cart.handleInput();
    cart.update(dt, SZEROKOSC);
    pendulum.update(dt, cart.getPivot(), cart.getAcceleration());

    if (collectibleCircle.collides(pendulum.getCirclePosition(), pendulum.getCircleRadius())) {
        collectibleCircle.respawn(WYSOKOSC, pendulum.getPendulumLength());
        score++;
        hud.setScore(score);
    }
    
    if (std::abs(pendulum.getTheta()) > 1.571f) {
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
    collectibleCircle.respawn(WYSOKOSC, pendulum.getPendulumLength());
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
    window.draw(collectibleCircle);
    window.draw(hud);
}

void Game::saveScore() {
    if (!savedScore) {
        lastScores.push_back({score, static_cast<int>(playTime)});

        if (lastScores.size() > MAX_WYNIKOW) { lastScores.erase(lastScores.begin()); } 
        std::ofstream file("wyniki.txt");
        for (const auto& w : lastScores) {
            file << w.points << " " << w.time << "\n";
            std::cout << "Zapisano: " + std::to_string(w.points) + " " + std::to_string(w.time) + "\n";
        }
        savedScore = true;
        screenScores.setScores(lastScores, SZEROKOSC);
    }
}

void Game::readScore() {
    std::ifstream file("wyniki.txt");
    Score s;
    while (file >> s.points >> s.time) {
        lastScores.push_back(s);
        std::cout << "Odczytano: " + std::to_string(s.points) + " " + std::to_string(s.time) + "\n";
    }
}