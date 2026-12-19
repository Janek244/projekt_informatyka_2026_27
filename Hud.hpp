#include <SFML/Graphics.hpp>

class Hud : public sf::Drawable {
    private:
        sf::Font font;
        sf::Text playTime;
        sf::Text score;
        void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    public: 
        Hud();
        void setScore(int score);
        void setPlayTime(int seconds);
};