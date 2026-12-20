#include <string>
#include "GameOverScreen.hpp"

GameOverScreen::GameOverScreen(sf::Font& font, float windowWidth, float windowHeight) :
    screen({windowWidth, windowHeight}),
    gameOverText(font, "Koniec Gry!", 50),
    stats(font, "", 40),
    saveQuestion(font, "Zapisac wynik? T / N", 40),
    exitDescription(font, "Aby rozpoczac nowa gre wcisnij R", 40)
{
    float start = windowHeight / 3.f;

    screen.setFillColor(sf::Color(0, 0, 0, 150));
    gameOverText.setPosition({windowWidth / 2.f, start});
    stats.setPosition({windowWidth / 2.f, start + 60.f});
    saveQuestion.setPosition({windowWidth / 2.f, start + 120.f});
    exitDescription.setPosition({windowWidth / 2.f, start + 180.f});
    
    centerText(gameOverText);
    centerText(saveQuestion);
    centerText(exitDescription);
}

void GameOverScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(screen, states);
    target.draw(gameOverText, states);
    target.draw(stats, states);
    target.draw(saveQuestion, states);
    target.draw(exitDescription, states);
}

void GameOverScreen::setStats(int points, int playTime) {
    std::string statsText = "Zdobyte punkty: " + std::to_string(points);

    if (playTime < 60) {
        statsText += ", Czas gry: " + std::to_string(playTime) + "s";
    } else {
        statsText += ", Czas gry: " + std::to_string(playTime / 60) + "m " + std::to_string(playTime % 60) + "s";
    }
    stats.setString(statsText);
    centerText(stats);
}

void GameOverScreen::centerText(sf::Text& text) {
    sf::FloatRect b = text.getLocalBounds();
    text.setOrigin(b.position + b.size / 2.f);
}