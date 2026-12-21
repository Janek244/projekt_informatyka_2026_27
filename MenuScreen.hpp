#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class MenuScreen : public sf::Drawable {
    private:
        sf::Text title;
        std::vector<sf::Text> options;
        int selected = 0; 
        
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
        void updateColors();
    public:
        MenuScreen(sf::Font& font, float windowWidth, float windowHeight);
        void moveUp();
        void moveDown();
        int getSelected() const { return selected; };
};