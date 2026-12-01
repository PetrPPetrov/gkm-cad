// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#pragma once

#include <cstdint>
#include <limits>

namespace GkmCad {

using Index = std::uint32_t;
constexpr Index INVALID_INDEX = std::numeric_limits<Index>::max();

enum class VertexId : Index {};

}
