#pragma once

#include "voxel_engine/physics/physics.h"

namespace voxeng::client {

/// input of the current frame, filled by Client::movePlayer and consumed by Client::updatePlayer.
struct PlayerInput {
    float forward = 0.0f;   // -1 (backward) to 1 (forward)
    float strafe = 0.0f;    // -1 (left) to 1 (right)
    float vertical = 0.0f;  // -1 (down) to 1 (up, jump when walking)
};

/// the player's physical state. The camera is only a view of it (eye = pos + PLAYER_EYE_OFFSET).
struct PlayerState {
    WorldCoord pos;  // feet (min corner of the player's box)
    physics::Body body;
    PlayerInput input;
    bool fly_mode = false;
};

}
