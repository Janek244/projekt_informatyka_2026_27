#include <string>
#include "ScreenScores.hpp"
#include "config.h"
#include "TimeFormat.hpp"

ScreenScores::ScreenScores(sf::Font& font, float windowWidth, float windowHeight) :
    title(font, "Ostatnie wyniki:", 50),
    list(font, "Brak wynikow!", 40) {
        float start = 100.f;
        title.setPosition({windowWidth / 2.f, start});
        list.setPosition({windowWidth / 2.f, start + 60.f});
        centerText(title);
        centerText(list);
    }

void ScreenScores::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(title, states);
    target.draw(list, states);
}

void ScreenScores::centerText(sf::Text& text, bool centerVertically) {
    sf::FloatRect b = text.getLocalBounds();
    float originY;
    if (centerVertically) {
        originY = b.position.y + b.size.y / 2.f;
    } else {
        originY = b.position.y;
    }
    text.setOrigin({b.position.x + b.size.x / 2.f, originY});
}

void ScreenScores::setScores(const std::vector<Score>& lastScores, float windowWidth) {
    if (!lastScores.empty()) {
        std::string s;

        for (int i = 0; i < lastScores.size(); i++) {
            s += std::to_string(i + 1) + ".    " + std::to_string(lastScores[i].points) + " pkt, " + formatTime(lastScores[i].time) + "\n";
        }
        list.setString(s);
        list.setPosition({windowWidth / 2.f, 160.f});
        centerText(list, false);
    }
}