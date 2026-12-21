#include <string>
#include "Hud.hpp"
#include "config.h"
#include "TimeFormat.hpp"

Hud::Hud(sf::Font& font) :
    playTime(font, "Czas gry: 0s", 30),
    score(font, "Zdobyte punkty: 0", 30)
{
    playTime.setFillColor(KOLOR_TEKSTU);
    playTime.setPosition({20.f, 20.f});
    
    score.setFillColor(KOLOR_TEKSTU);
    score.setPosition({20.f, 60.f});
}

void Hud::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(playTime, states);
    target.draw(score, states);
}

void Hud::setScore(int gameScore) {
    std::string newScoreText("Zdobyte punkty: ");
    newScoreText  = newScoreText + std::to_string(gameScore);
    score.setString(newScoreText);
}

void Hud::setPlayTime(int seconds) {
    playTime.setString("Czas gry: " + formatTime(seconds));
}