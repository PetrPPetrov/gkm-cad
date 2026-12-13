# Copyright 2026 Petr Petrov. All rights reserved.
# License: https://github.com/PetrPPetrov/gkm-cad/blob/main/LICENSE

add_executable(gkm_tests
${PROJECT_SOURCE_DIR}/tests/test_main.cpp
${PROJECT_SOURCE_DIR}/tests/test_range.cpp
${PROJECT_SOURCE_DIR}/tests/test_vec4.cpp
${PROJECT_SOURCE_DIR}/tests/test_vec2.cpp
${PROJECT_SOURCE_DIR}/tests/topology/test_vertex_arena.cpp
)

target_link_libraries(gkm_tests PRIVATE gkm_cad doctest::doctest)
add_test(NAME gkm_tests COMMAND gkm_tests)
