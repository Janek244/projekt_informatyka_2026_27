#pragma once
#include <SFML/Graphics.hpp>

// kolory
const sf::Color KOLOR_TLA(24, 26, 33);        // prawie czarny granat
const sf::Color KOLOR_WOZKA(90, 98, 112);     // stalowoszary
const sf::Color KOLOR_WAHADLA(240, 240, 240); // złamana biel
const sf::Color KOLOR_KULI(255, 196, 0);      // bursztyn
const sf::Color KOLOR_PUNKTU(0, 200, 140);    // szmaragd
const sf::Color KOLOR_TEKSTU(220, 224, 230); 

const int MAX_WYNIKOW = 10;

struct Score {
    int points;
    int time;
};