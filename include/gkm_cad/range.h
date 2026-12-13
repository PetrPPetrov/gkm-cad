// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#pragma once

#include <cassert>

namespace GkmCad {

class Range {
    double m_min;
    double m_max;

public:
    Range() noexcept : m_min(0.0), m_max(0.0) {}
    Range(double min, double max) noexcept : m_min(min), m_max(max) {
        assert(min <= max);
    }

    double min() const noexcept { return m_min; }
    double max() const noexcept { return m_max; }

    bool contains(double value) const noexcept {
        return value >= m_min && value <= m_max;
    }

    constexpr double length() const noexcept {
        return m_max - m_min;
    }
};

inline double min(const Range& range) noexcept {
    return range.min();
}

inline double max(const Range& range) noexcept {
    return range.max();
}

}
