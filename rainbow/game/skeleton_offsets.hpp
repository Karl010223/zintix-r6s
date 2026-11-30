// ============================================================================
// Rainbow Six Siege — Skeleton Hierarchy & Bone Transform Offsets
// ============================================================================

#pragma once
#include <cstdint>

namespace SkeletonOffsets {
    constexpr uintptr_t SkeletonComponent   = 0x2c0;
    constexpr uintptr_t CachedTransformPtr  = 0x220;
    constexpr uintptr_t CachedBoneCount     = 0x218;
    constexpr uintptr_t SkeletonInstance    = 0xb8;
    constexpr uintptr_t BoneCount           = 0x40;
    constexpr uintptr_t BoneFlag            = 0x80;
    constexpr uintptr_t BoneStride          = 0x18;
    constexpr uintptr_t GlobalSkeletonTable = 0x13a371e0;
    constexpr uintptr_t GlobalTableStride   = 0x60;
}
