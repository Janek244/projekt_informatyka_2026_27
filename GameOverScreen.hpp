#pragma once
#include <SFML/Graphics.hpp>

class GameOverScreen : public sf::Drawable {
    private:
        sf::RectangleShape screen;
        sf::Text gameOverText;
        sf::Text stats;
        sf::Text saveQuestion;
        sf::Text exitDescription;

        void centerText(sf::Text& text);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    public:
        GameOverScreen(sf::Font& font, float windowWidth, float windowHeight);
        void setStats(int points, int playTime);
};
