#include "doctest.h"
#include "Pendulum.hpp"

TEST_CASE("Wahadlo na starcie stoi pionowo") {
    Pendulum wahadlo(350.f, {800.f, 700.f});

    CHECK(wahadlo.getTheta() == 0.f);
    CHECK_FALSE(wahadlo.hasFallen());
}

TEST_CASE("Wahadlo przechylone ponad 90 stopni jest przewrocone") {
    Pendulum wahadlo(350.f, {800.f, 700.f});

    wahadlo.setTheta(2.f);   // ok. 115 stopni

    CHECK(wahadlo.hasFallen());
}

TEST_CASE("Ruch wozka w prawo przechyla wahadlo w lewo") {
    Pendulum wahadlo(350.f, {800.f, 700.f});

    wahadlo.update(0.016f, {800.f, 700.f}, 500.f);   // przyspieszenie wozka w prawo

    CHECK(wahadlo.getTheta() < 0.f);
}

TEST_CASE("Restart ustawia wahadlo pionowo") {
    Pendulum wahadlo(350.f, {800.f, 700.f});
    wahadlo.setTheta(1.f);

    wahadlo.restart();

    CHECK(wahadlo.getTheta() == 0.f);
}