// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-cad/blob/main/LICENSE

#include <doctest/doctest.h>
#include <gkm_cad/index.h>
#include <gkm_cad/topology/vertex_arena.h>

using namespace GkmCad;
using namespace GkmCad::Topology;

TEST_CASE("VertexArena: initial state is empty") {
    VertexArena arena;
    CHECK(arena.size() == 0);
    CHECK(!arena.isValid(VertexId{ 0 }));
    CHECK(!arena.isValid(VertexId{ INVALID_INDEX }));
}

TEST_CASE("VertexArena: createVertex adds point and returns valid ID") {
    VertexArena arena;
    Vec4 p(1.0, 2.0, 3.0, 1.0);

    VertexId id = arena.createVertex(p);

    CHECK(arena.size() == 1);
    CHECK(arena.isValid(id));
    CHECK(static_cast<Index>(id) == 0);

    const Vec4& read_p = arena.getPoint(id);
    CHECK(read_p.x() == doctest::Approx(1.0));
    CHECK(read_p.y() == doctest::Approx(2.0));
    CHECK(read_p.z() == doctest::Approx(3.0));
    CHECK(read_p.w() == doctest::Approx(1.0));
}

TEST_CASE("VertexArena: point() allows modification") {
    VertexArena arena;
    VertexId id = arena.createVertex(Vec4(0.0, 0.0, 0.0, 1.0));

    arena.point(id) = Vec4(5.0, 6.0, 7.0, 1.0);

    CHECK(arena.getPoint(id).x() == doctest::Approx(5.0));
    CHECK(arena.getPoint(id).y() == doctest::Approx(6.0));
    CHECK(arena.getPoint(id).z() == doctest::Approx(7.0));
}

TEST_CASE("VertexArena: isValid correctly rejects out-of-bounds IDs") {
    VertexArena arena;
    arena.createVertex(Vec4(1.0, 1.0, 1.0, 1.0)); // size becomes 1, valid ID is 0

    CHECK(!arena.isValid(VertexId{ INVALID_INDEX }));
    CHECK(!arena.isValid(VertexId{ 1 }));
    CHECK(!arena.isValid(VertexId{ static_cast<Index>(-1) }));
}

TEST_CASE("VertexArena: reserve prevents reallocation and works correctly") {
    VertexArena arena;
    arena.reserve(100);

    CHECK(arena.size() == 0);

    for (int i = 0; i < 100; ++i) {
        VertexId id = arena.createVertex(Vec4(static_cast<double>(i), 0.0, 0.0, 1.0));
        CHECK(arena.isValid(id));
        CHECK(static_cast<Index>(id) == i);
    }

    CHECK(arena.size() == 100);
}

TEST_CASE("VertexArena: clear resets state and invalidates old IDs") {
    VertexArena arena;
    VertexId id1 = arena.createVertex(Vec4(1.0, 0.0, 0.0, 1.0));
    VertexId id2 = arena.createVertex(Vec4(2.0, 0.0, 0.0, 1.0));

    CHECK(arena.size() == 2);
    CHECK(arena.isValid(id1));
    CHECK(arena.isValid(id2));

    arena.clear();

    CHECK(arena.size() == 0);
    CHECK(!arena.isValid(id1));
    CHECK(!arena.isValid(id2));

    VertexId id3 = arena.createVertex(Vec4(3.0, 0.0, 0.0, 1.0));
    CHECK(static_cast<Index>(id3) == 0);
    CHECK(arena.isValid(id3));
}

TEST_CASE("VertexArena: multiple vertices maintain correct indices") {
    VertexArena arena;
    VertexId v0 = arena.createVertex(Vec4(0.0, 0.0, 0.0, 1.0));
    VertexId v1 = arena.createVertex(Vec4(1.0, 1.0, 1.0, 1.0));
    VertexId v2 = arena.createVertex(Vec4(2.0, 2.0, 2.0, 1.0));

    CHECK(static_cast<Index>(v0) == 0);
    CHECK(static_cast<Index>(v1) == 1);
    CHECK(static_cast<Index>(v2) == 2);

    CHECK(arena.getPoint(v1).x() == doctest::Approx(1.0));
}
