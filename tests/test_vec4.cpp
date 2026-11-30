// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#include <doctest/doctest.h>
#include "gkm_cad/vec4.h"

using GkmCad::Vec4;

TEST_CASE("Vec4: default constructor initializes all components") {
    Vec4 v;
    CHECK(v.x() == doctest::Approx(0.0));
    CHECK(v.y() == doctest::Approx(0.0));
    CHECK(v.z() == doctest::Approx(0.0));
    CHECK(v.w() == doctest::Approx(1.0));
}

TEST_CASE("Vec4: constructor initializes all components") {
    Vec4 v(1.0, 2.0, 3.0, 4.0);
    CHECK(v.x() == doctest::Approx(1.0));
    CHECK(v.y() == doctest::Approx(2.0));
    CHECK(v.z() == doctest::Approx(3.0));
    CHECK(v.w() == doctest::Approx(4.0));
}

TEST_CASE("Vec4: constant accessors") {
    const Vec4 v(1.0, 2.0, 3.0, 4.0);
    CHECK(v.x() == doctest::Approx(1.0));
    CHECK(v.y() == doctest::Approx(2.0));
    CHECK(v.z() == doctest::Approx(3.0));
    CHECK(v.w() == doctest::Approx(4.0));
}

TEST_CASE("Vec4: non-constant accessors") {
    Vec4 v(1.0, 2.0, 3.0, 4.0);
    CHECK(v.x() == doctest::Approx(1.0));
    CHECK(v.y() == doctest::Approx(2.0));
    CHECK(v.z() == doctest::Approx(3.0));
    CHECK(v.w() == doctest::Approx(4.0));
    v.x() += 1.0;
    v.y() += 2.0;
    v.z() += 3.0;
    v.w() += 4.0;
    CHECK(v.x() == doctest::Approx(2.0));
    CHECK(v.y() == doctest::Approx(4.0));
    CHECK(v.z() == doctest::Approx(6.0));
    CHECK(v.w() == doctest::Approx(8.0));
}

TEST_CASE("Vec4: stand-alone constant accessors") {
    const Vec4 v(1.0, 2.0, 3.0, 4.0);
    CHECK(x(v) == doctest::Approx(1.0));
    CHECK(y(v) == doctest::Approx(2.0));
    CHECK(z(v) == doctest::Approx(3.0));
    CHECK(w(v) == doctest::Approx(4.0));
}

TEST_CASE("Vec4: non-constant stand-alone accessors") {
    Vec4 v(1.0, 2.0, 3.0, 4.0);
    CHECK(x(v) == doctest::Approx(1.0));
    CHECK(y(v) == doctest::Approx(2.0));
    CHECK(z(v) == doctest::Approx(3.0));
    CHECK(w(v) == doctest::Approx(4.0));
    x(v) += 1.0;
    y(v) += 2.0;
    z(v) += 3.0;
    w(v) += 4.0;
    CHECK(x(v) == doctest::Approx(2.0));
    CHECK(y(v) == doctest::Approx(4.0));
    CHECK(z(v) == doctest::Approx(6.0));
    CHECK(w(v) == doctest::Approx(8.0));
}

TEST_CASE("Vec4: operator+ adds component-wise") {
    Vec4 a(1.0, 2.0, 3.0, 4.0);
    Vec4 b(10.0, 20.0, 30.0, 40.0);
    Vec4 c = a + b;
    CHECK(c.x() == doctest::Approx(11.0));
    CHECK(c.y() == doctest::Approx(22.0));
    CHECK(c.z() == doctest::Approx(33.0));
    CHECK(c.w() == doctest::Approx(44.0));
}

TEST_CASE("Vec4: operator- subs component-wise") {
    Vec4 a(10.0, 20.0, 30.0, 40.0);
    Vec4 b(5.0, 2.0, 3.0, 4.0);
    Vec4 c = a - b;
    CHECK(c.x() == doctest::Approx(5.0));
    CHECK(c.y() == doctest::Approx(18.0));
    CHECK(c.z() == doctest::Approx(27.0));
    CHECK(c.w() == doctest::Approx(36.0));
}

TEST_CASE("Vec4: operator+= modifies left operand in place") {
    Vec4 a(1.0, 2.0, 3.0, 4.0);
    Vec4 b(10.0, 20.0, 30.0, 40.0);
    Vec4& result = (a += b);
    CHECK(&result == &a);
    CHECK(a.x() == doctest::Approx(11.0));
    CHECK(a.y() == doctest::Approx(22.0));
    CHECK(a.z() == doctest::Approx(33.0));
    CHECK(a.w() == doctest::Approx(44.0));
}

TEST_CASE("Vec4: operator-= modifies left operand in place") {
    Vec4 a(11.0, 12.0, 13.0, 14.0);
    Vec4 b(1.0, 2.0, 3.0, 4.0);
    Vec4& result = (a -= b);
    CHECK(&result == &a);
    CHECK(a.x() == doctest::Approx(10.0));
    CHECK(a.y() == doctest::Approx(10.0));
    CHECK(a.z() == doctest::Approx(10.0));
    CHECK(a.w() == doctest::Approx(10.0));
}

TEST_CASE("Vec4: dotProduct is commutative") {
    Vec4 a(1.0, 2.0, 3.0, 4.0);
    Vec4 b(5.0, 6.0, 7.0, 8.0);
    CHECK(dotProduct(a, b) == doctest::Approx(dotProduct(b, a)));
}

TEST_CASE("Vec4: dotProduct is distributive over addition") {
    Vec4 a(1.0, 2.0, 3.0, 4.0);
    Vec4 b(5.0, 6.0, 7.0, 8.0);
    Vec4 c(9.0, 10.0, 11.0, 12.0);
    CHECK(dotProduct(a, b + c) == doctest::Approx(dotProduct(a, b) + dotProduct(a, c)));
}

TEST_CASE("Vec4: dotProduct of vector with itself equals squared length") {
    Vec4 v(3.0, 4.0, 0.0, 0.0);
    CHECK(dotProduct(v, v) == doctest::Approx(25.0));
}

TEST_CASE("Vec4: dotProduct of orthogonal vectors is zero") {
    Vec4 a(1.0, 0.0, 0.0, 0.0);
    Vec4 b(0.0, 1.0, 0.0, 0.0);
    CHECK(dotProduct(a, b) == doctest::Approx(0.0));

    Vec4 c(1.0, 2.0, 3.0, 4.0);
    Vec4 d(4.0, -3.0, 2.0, -1.0);
    CHECK(dotProduct(c, d) == doctest::Approx(0.0));
}

TEST_CASE("Vec4: dotProduct of orthogonal vectors is zero") {
    Vec4 a(1.0, 0.0, 0.0, 0.0);
    Vec4 b(0.0, 1.0, 0.0, 0.0);
    CHECK(dotProduct(a, b) == doctest::Approx(0.0));

    Vec4 c(1.0, 2.0, 3.0, 4.0);
    Vec4 d(4.0, -3.0, 2.0, -1.0);
    CHECK(dotProduct(c, d) == doctest::Approx(0.0));
}

TEST_CASE("Vec4: dotProduct with negative components") {
    Vec4 a(1.0, -2.0, 3.0, -4.0);
    Vec4 b(-1.0, 2.0, -3.0, 4.0);

    CHECK(dotProduct(a, b) == doctest::Approx(-30.0));
}

TEST_CASE("Vec4: crossProduct of basis vectors") {
    Vec4 i(1.0, 0.0, 0.0, 0.0);
    Vec4 j(0.0, 1.0, 0.0, 0.0);
    Vec4 k(0.0, 0.0, 1.0, 0.0);

    Vec4 ij = crossProduct(i, j);
    CHECK(ij.x() == doctest::Approx(0.0));
    CHECK(ij.y() == doctest::Approx(0.0));
    CHECK(ij.z() == doctest::Approx(1.0));
    CHECK(ij.w() == doctest::Approx(0.0)); // w = 0

    // j × k = i
    Vec4 jk = crossProduct(j, k);
    CHECK(jk.x() == doctest::Approx(1.0));
    CHECK(jk.y() == doctest::Approx(0.0));
    CHECK(jk.z() == doctest::Approx(0.0));
}

TEST_CASE("Vec4: crossProduct is anti-commutative") {
    Vec4 a(1.0, 2.0, 3.0, 0.0);
    Vec4 b(4.0, 5.0, 6.0, 0.0);
    Vec4 ab = crossProduct(a, b);
    Vec4 ba = crossProduct(b, a);

    CHECK(ab.x() == doctest::Approx(-ba.x()));
    CHECK(ab.y() == doctest::Approx(-ba.y()));
    CHECK(ab.z() == doctest::Approx(-ba.z()));
}

TEST_CASE("Vec4: crossProduct result is orthogonal to inputs") {
    Vec4 a(1.0, 2.0, 3.0, 0.0);
    Vec4 b(4.0, 5.0, 6.0, 0.0);
    Vec4 c = crossProduct(a, b);

    CHECK(dotProduct(c, a) == doctest::Approx(0.0));
    CHECK(dotProduct(c, b) == doctest::Approx(0.0));
}

TEST_CASE("Vec4: crossProduct of parallel vectors is zero") {
    Vec4 a(1.0, 2.0, 3.0, 0.0);
    Vec4 b(2.0, 4.0, 6.0, 0.0); // b = 2 * a
    Vec4 c = crossProduct(a, b);

    CHECK(c.x() == doctest::Approx(0.0));
    CHECK(c.y() == doctest::Approx(0.0));
    CHECK(c.z() == doctest::Approx(0.0));
}

TEST_CASE("Vec4: crossProduct always sets w to zero") {
    Vec4 a(1.0, 2.0, 3.0, 5.0); // w = 5
    Vec4 b(4.0, 5.0, 6.0, 7.0); // w = 7
    Vec4 c = crossProduct(a, b);
    CHECK(c.w() == doctest::Approx(0.0));
}
