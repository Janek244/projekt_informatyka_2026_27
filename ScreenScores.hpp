#include <SFML/Graphics.hpp>
#include <vector>
#include "config.h"

class ScreenScores : public sf::Drawable {
    private:
        sf::Text title;
        sf::Text list;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    public:
        ScreenScores(sf::Font& font, float windowWidth, float windowHeight);
        void setScores(std::vector<Score>& lastScores, float windowWidth);
        void centerText(sf::Text& text, bool centerVertically = true);
};