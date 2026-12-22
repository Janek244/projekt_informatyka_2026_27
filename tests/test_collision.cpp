#include "doctest.h"
#include "Collision.hpp"

TEST_CASE("Kola nachodzace na siebie koliduja") {
    CHECK(circleCollide({0.f, 0.f}, 20.f, {10.f, 0.f}, 20.f));
}

TEST_CASE("Kola daleko od siebie nie koliduja") {
    CHECK_FALSE(circleCollide({0.f, 0.f}, 20.f, {100.f, 0.f}, 20.f));
}

TEST_CASE("Kola stykajace sie krawedzia nie koliduja") {
    // odleglosc 40 = 20 + 20
    CHECK_FALSE(circleCollide({0.f, 0.f}, 20.f, {40.f, 0.f}, 20.f));
}