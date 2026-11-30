// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#include <doctest/doctest.h>
#include "gkm_cad/vec2.h"

using GkmCad::Vec2;

TEST_CASE("Vec2: default constructor initializes all components") {
    Vec2 v;
    CHECK(v.x() == doctest::Approx(0.0));
    CHECK(v.y() == doctest::Approx(0.0));
}

TEST_CASE("Vec2: constructor initializes all components") {
    Vec2 v(1.0, 2.0);
    CHECK(v.x() == doctest::Approx(1.0));
    CHECK(v.y() == doctest::Approx(2.0));
}

TEST_CASE("Vec2: constant accessors") {
    const Vec2 v(1.0, 2.0);
    CHECK(v.x() == doctest::Approx(1.0));
    CHECK(v.y() == doctest::Approx(2.0));
}

TEST_CASE("Vec2: non-constant accessors") {
    Vec2 v(1.0, 2.0);
    CHECK(v.x() == doctest::Approx(1.0));
    CHECK(v.y() == doctest::Approx(2.0));
    v.x() += 1.0;
    v.y() += 2.0;
    CHECK(v.x() == doctest::Approx(2.0));
    CHECK(v.y() == doctest::Approx(4.0));
}

TEST_CASE("Vec2: stand-alone constant accessors") {
    const Vec2 v(1.0, 2.0);
    CHECK(x(v) == doctest::Approx(1.0));
    CHECK(y(v) == doctest::Approx(2.0));
}

TEST_CASE("Vec2: non-constant stand-alone accessors") {
    Vec2 v(1.0, 2.0);
    CHECK(x(v) == doctest::Approx(1.0));
    CHECK(y(v) == doctest::Approx(2.0));
    x(v) += 1.0;
    y(v) += 2.0;
    CHECK(x(v) == doctest::Approx(2.0));
    CHECK(y(v) == doctest::Approx(4.0));
}

TEST_CASE("Vec2: operator+ adds component-wise") {
    Vec2 a(1.0, 2.0);
    Vec2 b(10.0, 20.0);
    Vec2 c = a + b;
    CHECK(c.x() == doctest::Approx(11.0));
    CHECK(c.y() == doctest::Approx(22.0));
}

TEST_CASE("Vec2: operator- subs component-wise") {
    Vec2 a(10.0, 20.0);
    Vec2 b(5.0, 2.0);
    Vec2 c = a - b;
    CHECK(c.x() == doctest::Approx(5.0));
    CHECK(c.y() == doctest::Approx(18.0));
}

TEST_CASE("Vec2: operator+= modifies left operand in place") {
    Vec2 a(1.0, 2.0);
    Vec2 b(10.0, 20.0);
    Vec2& result = (a += b);
    CHECK(&result == &a);
    CHECK(a.x() == doctest::Approx(11.0));
    CHECK(a.y() == doctest::Approx(22.0));
}

TEST_CASE("Vec2: operator-= modifies left operand in place") {
    Vec2 a(11.0, 12.0);
    Vec2 b(1.0, 2.0);
    Vec2& result = (a -= b);
    CHECK(&result == &a);
    CHECK(a.x() == doctest::Approx(10.0));
    CHECK(a.y() == doctest::Approx(10.0));
}

TEST_CASE("Vec2: dotProduct is commutative") {
    Vec2 a(1.0, 2.0);
    Vec2 b(5.0, 6.0);
    CHECK(dotProduct(a, b) == doctest::Approx(dotProduct(b, a)));
}

TEST_CASE("Vec2: dotProduct is distributive over addition") {
    Vec2 a(1.0, 2.0);
    Vec2 b(5.0, 6.0);
    Vec2 c(9.0, 10.0);
    CHECK(dotProduct(a, b + c) == doctest::Approx(dotProduct(a, b) + dotProduct(a, c)));
}

TEST_CASE("Vec2: dotProduct of vector with itself equals squared length") {
    Vec2 v(3.0, 4.0);
    CHECK(dotProduct(v, v) == doctest::Approx(25.0));
}

TEST_CASE("Vec2: dotProduct of orthogonal vectors is zero") {
    Vec2 a(1.0, 0.0);
    Vec2 b(0.0, 1.0);
    CHECK(dotProduct(a, b) == doctest::Approx(0.0));

    Vec2 c(1.0, 1.0);
    Vec2 d(-1.0, 1.0);
    CHECK(dotProduct(c, d) == doctest::Approx(0.0));
}

TEST_CASE("Vec2: dotProduct with negative components") {
    Vec2 a(1.0, -2.0);
    Vec2 b(-1.0, 2.0);

    CHECK(dotProduct(a, b) == doctest::Approx(-5.0));
}
