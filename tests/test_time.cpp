#include "doctest.h"
#include "TimeFormat.hpp"

TEST_CASE("Czas ponizej minuty pokazuje same sekundy") {
    CHECK(formatTime(59) == "59s");
}

TEST_CASE("Czas od minuty pokazuje minuty i sekundy") {
    CHECK(formatTime(60) == "1m 0s");
    CHECK(formatTime(125) == "2m 5s");
}