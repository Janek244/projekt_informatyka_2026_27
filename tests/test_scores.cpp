#include "doctest.h"
#include "ScoreManager.hpp"
#include <sstream>

TEST_CASE("Dodany wynik jest na liscie") {
    ScoreManager wyniki;

    wyniki.add({5, 30});

    CHECK(wyniki.getScores().size() == 1);
    CHECK(wyniki.getScores()[0].points == 5);
    CHECK(wyniki.getScores()[0].time == 30);
}

TEST_CASE("Lista pamieta najwyzej 10 wynikow") {
    ScoreManager wyniki;

    for (int i = 0; i < 15; i++) {
        wyniki.add({i, i});
    }

    CHECK(wyniki.getScores().size() == 10);
}

TEST_CASE("Zapisane wyniki mozna odczytac") {
    ScoreManager zapis;
    zapis.add({7, 42});
    std::stringstream plik;

    zapis.save(plik);
    ScoreManager odczyt;
    odczyt.load(plik);

    CHECK(odczyt.getScores().size() == 1);
    CHECK(odczyt.getScores()[0].points == 7);
    CHECK(odczyt.getScores()[0].time == 42);
}