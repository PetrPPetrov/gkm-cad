// Copyright 2026 Petr Petrov. All rights reserved.
// License: https://github.com/PetrPPetrov/gkm-local/blob/main/LICENSE

#include <gkm_cad/index.h>
#include <gkm_cad/range.h>
#include <gkm_cad/vec2.h>
#include <gkm_cad/vec4.h>
#include <gkm_cad/version.h>
#include <gkm_cad/topology/vertex_arena.h>

int GkmCad::getMajorVersion() {
    return MAJOR_VERSION;
}

int GkmCad::getMinorVersion() {
    return MINOR_VERSION;
}

int GkmCad::getPatchVersion() {
    return PATCH_VERSION;
}
