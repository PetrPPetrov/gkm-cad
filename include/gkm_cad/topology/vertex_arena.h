// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#pragma once

#include <cassert>
#include <vector>
#include <gkm_cad/index.h>
#include <gkm_cad/vec4.h>

namespace GkmCad { namespace Topology {

enum class VertexId : Index {};

class VertexArena {
    std::vector<Vec4> m_data;

public:
    VertexId createVertex(const Vec4& point) noexcept {
        m_data.push_back(point);
        return VertexId{ static_cast<Index>(m_data.size() - 1) };
    }

    void reserve(Index count) noexcept {
        m_data.reserve(count);
    }

    Index size() const noexcept {
        return static_cast<Index>(m_data.size());
    }

    void clear() noexcept {
        m_data.clear();
        m_data.shrink_to_fit();
    }

    const Vec4& getPoint(VertexId vertex_id) const noexcept {
        assert(isValid(vertex_id) && "Invalid or out-of-bounds VertexId");
        return m_data[static_cast<Index>(vertex_id)];
    }

    Vec4& point(VertexId vertex_id) noexcept {
        assert(isValid(vertex_id) && "Invalid or out-of-bounds VertexId");
        return m_data[static_cast<Index>(vertex_id)];
    }

    bool isValid(VertexId vertex_id) const noexcept {
        Index idx = static_cast<Index>(vertex_id);
        return idx != INVALID_INDEX && idx < m_data.size();
    }
};

}}
