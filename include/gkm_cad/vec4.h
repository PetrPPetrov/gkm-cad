// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#pragma once

namespace GkmCad {

class Vec4 {
    double m_x, m_y, m_z, m_w;

public:
    Vec4() noexcept : m_x(0.0), m_y(0.0), m_z(0.0), m_w(1.0) {}
    Vec4(double x, double y, double z, double w) noexcept : m_x(x), m_y(y), m_z(z), m_w(w) {}

    double x() const noexcept { return m_x; }
    double y() const noexcept { return m_y; }
    double z() const noexcept { return m_z; }
    double w() const noexcept { return m_w; }

    double& x() noexcept { return m_x; }
    double& y() noexcept { return m_y; }
    double& z() noexcept { return m_z; }
    double& w() noexcept { return m_w; }

    inline Vec4& operator+=(const Vec4& other) noexcept;
    inline Vec4& operator-=(const Vec4& other) noexcept;
};

inline double x(const Vec4& vec) noexcept {
    return vec.x();
}

inline double y(const Vec4& vec) noexcept {
    return vec.y();
}

inline double z(const Vec4& vec) noexcept {
    return vec.z();
}

inline double w(const Vec4& vec) noexcept {
    return vec.w();
}

inline double& x(Vec4& vec) noexcept {
    return vec.x();
}

inline double& y(Vec4& vec) noexcept {
    return vec.y();
}

inline double& z(Vec4& vec) noexcept {
    return vec.z();
}

inline double& w(Vec4& vec) noexcept {
    return vec.w();
}

inline Vec4 operator+(const Vec4& a, const Vec4& b) noexcept {
    return Vec4(
        a.x() + b.x(),
        a.y() + b.y(),
        a.z() + b.z(),
        a.w() + b.w()
    );
}

inline Vec4 operator-(const Vec4& a, const Vec4& b) noexcept {
    return Vec4(
        a.x() - b.x(),
        a.y() - b.y(),
        a.z() - b.z(),
        a.w() - b.w()
    );
}

inline double dotProduct(const Vec4& a, const Vec4& b) noexcept {
    return a.x() * b.x() + a.y() * b.y() + a.z() * b.z() + a.w() * b.w();
}

inline Vec4 crossProduct(const Vec4& a, const Vec4& b) noexcept {
    return Vec4(
        a.y() * b.z() - a.z() * b.y(),
        a.z() * b.x() - a.x() * b.z(),
        a.x() * b.y() - a.y() * b.x(),
        0.0 // For vectors w-component should be zero.
    );
}

inline Vec4& Vec4::operator+=(const Vec4& other) noexcept {
    x() += other.x();
    y() += other.y();
    z() += other.z();
    w() += other.w();
    return *this;
}

inline Vec4& Vec4::operator-=(const Vec4& other) noexcept {
    x() -= other.x();
    y() -= other.y();
    z() -= other.z();
    w() -= other.w();
    return *this;
}

}
