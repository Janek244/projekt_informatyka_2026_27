#include "MenuScreen.hpp"
#include "config.h"

MenuScreen::MenuScreen(sf::Font& font, float windowWidth, float windowHeight) :
    title(font, "Pendulum Game", 50)
{
    options.emplace_back(font, L"Start", 40);
    options.emplace_back(font, L"Wyswietl wyniki", 40);
    options.emplace_back(font, L"Wyjdz", 40);

    sf::FloatRect b = title.getLocalBounds();
    title.setOrigin(b.position + b.size / 2.f);
    title.setPosition({windowWidth / 2.f, windowHeight / 4.f});

    float start = windowHeight / 2.f;

    for (int i = 0; i < static_cast<int>(options.size()); i++) {
        sf::FloatRect bounds = options[i].getLocalBounds();
        options[i].setOrigin(bounds.position + bounds.size / 2.f);
        options[i].setPosition({windowWidth / 2.f, start + i * 60.f});
    }

    updateColors();
}

void MenuScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(title, states);

    for (const auto&  option: options) {
        target.draw(option, states);
    }
}

void MenuScreen::moveDown() {
    selected = (selected + 1) % static_cast<int>(options.size());
    updateColors();
}

void MenuScreen::moveUp() {
    selected = (selected - 1 + static_cast<int>(options.size())) % static_cast<int>(options.size());
    updateColors();
}

void MenuScreen::updateColors() {
    for (auto& option : options) {
        option.setFillColor(KOLOR_TEKSTU);
    }
    options[selected].setFillColor(KOLOR_KULI);
}