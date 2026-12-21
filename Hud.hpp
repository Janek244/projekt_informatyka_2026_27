#pragma once
#include <SFML/Graphics.hpp>

class Hud : public sf::Drawable {
    private:
        sf::Text playTime;
        sf::Text score;
        void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    public: 
        Hud(sf::Font& font);
        void setScore(int score);
        void setPlayTime(int seconds);
};