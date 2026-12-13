// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#pragma once

/// @namespace GkmCad::Curve
/// @brief 3D curves for B-rep modeling
///
/// @section concept Curve Concept
/// A type is considered Curve if it provides the following methods:
///   - Vec4 pointAt(double u) const noexcept
///   - Vec4 tangentAt(double u) const noexcept
///   - Range parameterRange() const noexcept
///
/// @section invariants Invariants
///   - pointAt(u).w() == 1.0 (result is a point)
///   - tangentAt(u).w() == 0.0 (result is a direction vector)
///   - tangentAt(u) != 0 (curve is non-degenerate)
///   - parameterRange().min() <= parameterRange().max()
///
/// @section contracts Method contracts
///
/// pointAt(u):
///   @pre u is within parameterRange()
///   @post result.w() == 1.0
///   @post result lies on the curve
///
/// tangentAt(u):
///   @pre u is within parameterRange()
///   @post result.w() == 0.0
///   @post result != 0
///   @post result is proportional to d/du pointAt(u)
///
/// parameterRange():
///   @post result.min() <= result.max()
///   @post for any u in the range result.min() <= u <= result.max(), pointAt(u) is defined
///
/// @section supported_types Supported types
///   - Line: straight line, range [-1e10, 1e10]
///   - Circle: full circle, range [0, 2pi]
///   - Arc: circular arc, range [uStart, uEnd]
///
