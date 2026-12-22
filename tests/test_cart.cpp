#include "doctest.h"
#include "Cart.h"

TEST_CASE("Wozek bez sterowania stoi w miejscu") {
    Cart wozek({800.f, 700.f}, {100.f, 50.f});

    wozek.setDirection(0.f);
    wozek.update(0.016f, 1600.f);

    CHECK(wozek.getPosition().x == 800.f);
}

TEST_CASE("Wozek jedzie w prawo") {
    Cart wozek({800.f, 700.f}, {100.f, 50.f});

    wozek.setDirection(1.f);
    wozek.update(0.016f, 1600.f);

    CHECK(wozek.getPosition().x > 800.f);
}

TEST_CASE("Wozek jedzie w lewo") {
    Cart wozek({800.f, 700.f}, {100.f, 50.f});

    wozek.setDirection(-1.f);
    wozek.update(0.016f, 1600.f);

    CHECK(wozek.getPosition().x < 800.f);
}

TEST_CASE("Wozek nie wyjezdza za prawa krawedz okna") {
    Cart wozek({800.f, 700.f}, {100.f, 50.f});

    for (int i = 0; i < 300; i++) {   // 5 sekund jazdy w prawo
        wozek.setDirection(1.f);
        wozek.update(0.016f, 1600.f);
    }

    CHECK(wozek.getPosition().x == 1550.f);   // 1600 - polowa szerokosci wozka
}

TEST_CASE("Restart wraca wozek na start") {
    Cart wozek({800.f, 700.f}, {100.f, 50.f});
    wozek.setDirection(1.f);
    wozek.update(0.016f, 1600.f);

    wozek.restart();

    CHECK(wozek.getPosition().x == 800.f);
    CHECK(wozek.getSpeed() == 0.f);
}