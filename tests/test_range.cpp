// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#include <doctest/doctest.h>
#include "gkm_cad/range.h"

using namespace GkmCad;

TEST_CASE("Range: default constructor") {
    Range r;
    CHECK(r.min() == doctest::Approx(0.0));
    CHECK(r.max() == doctest::Approx(0.0));
}

TEST_CASE("Range: constructor with parameters") {
    Range r(1.0, 5.0);
    CHECK(r.min() == doctest::Approx(1.0));
    CHECK(r.max() == doctest::Approx(5.0));
}

TEST_CASE("Range: contains") {
    Range r(0.0, 10.0);
    CHECK(r.contains(0.0));
    CHECK(r.contains(5.0));
    CHECK(r.contains(10.0));
    CHECK_FALSE(r.contains(-1.0));
    CHECK_FALSE(r.contains(11.0));
}

TEST_CASE("Range: length") {
    Range r(2.0, 7.0);
    CHECK(r.length() == doctest::Approx(5.0));

    Range r2(0.0, 0.0);
    CHECK(r2.length() == doctest::Approx(0.0));
}

TEST_CASE("Range: free functions min/max") {
    Range r(3.0, 8.0);
    CHECK(min(r) == doctest::Approx(3.0));
    CHECK(max(r) == doctest::Approx(8.0));
}
