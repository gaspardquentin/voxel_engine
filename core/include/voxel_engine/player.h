#pragma once

#include "voxel_engine/math_utils.h"

namespace voxeng {

/// player bounding box size. The box's min corner is at the feet.
constexpr Vec3f PLAYER_SIZE{0.6f, 1.8f, 0.6f};
/// eye position relative to the min corner of the player's box.
constexpr Vec3f PLAYER_EYE_OFFSET{0.3f, 1.6f, 0.3f};
/// height of a player jump, in blocks.
constexpr float PLAYER_JUMP_HEIGHT = 1.25f;

}
