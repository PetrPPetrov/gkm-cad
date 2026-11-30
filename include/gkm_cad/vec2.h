// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#pragma once

namespace GkmCad {

    class Vec2 {
        double m_x, m_y;

    public:
        Vec2() noexcept : m_x(0.0), m_y(0.0) {}
        Vec2(double x, double y) noexcept : m_x(x), m_y(y) {}

        double x() const noexcept { return m_x; }
        double y() const noexcept { return m_y; }

        double& x() noexcept { return m_x; }
        double& y() noexcept { return m_y; }

        inline Vec2& operator+=(const Vec2& other) noexcept;
        inline Vec2& operator-=(const Vec2& other) noexcept;
    };

    inline double x(const Vec2& vec) noexcept {
        return vec.x();
    }

    inline double y(const Vec2& vec) noexcept {
        return vec.y();
    }

    inline double& x(Vec2& vec) noexcept {
        return vec.x();
    }

    inline double& y(Vec2& vec) noexcept {
        return vec.y();
    }

    inline Vec2 operator+(const Vec2& a, const Vec2& b) noexcept {
        return Vec2(
            a.x() + b.x(),
            a.y() + b.y()
        );
    }

    inline Vec2 operator-(const Vec2& a, const Vec2& b) noexcept {
        return Vec2(
            a.x() - b.x(),
            a.y() - b.y()
        );
    }

    inline double dotProduct(const Vec2& a, const Vec2& b) noexcept {
        return a.x() * b.x() + a.y() * b.y();
    }

    inline Vec2& Vec2::operator+=(const Vec2& other) noexcept {
        x() += other.x();
        y() += other.y();
        return *this;
    }

    inline Vec2& Vec2::operator-=(const Vec2& other) noexcept {
        x() -= other.x();
        y() -= other.y();
        return *this;
    }

}
