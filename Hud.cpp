#include <string>
#include "Hud.hpp"
#include "config.h"

Hud::Hud() :
    font("arial.ttf"),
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
    std::string newPlaytime("Czas gry: ");
    if (seconds < 60) {
        newPlaytime = newPlaytime + std::to_string(seconds) + "s";
    } else {
        newPlaytime = newPlaytime + std::to_string(seconds / 60)  + "m " + std::to_string(seconds % 60) + "s";
    }
    playTime.setString(newPlaytime);
}
