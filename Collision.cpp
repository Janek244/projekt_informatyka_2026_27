#include "Collision.hpp"

bool circleCollide(sf::Vector2f srodekA, float promienA, sf::Vector2f srodekB, float promienB) {
    float dx = srodekA.x - srodekB.x;
    float dy = srodekA.y - srodekB.y;
    float sumaPromieni = promienA + promienB;
    return dx * dx + dy * dy < sumaPromieni * sumaPromieni;
}