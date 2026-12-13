#pragma once

#include "voxel_engine/math_utils.h"
#include "voxel_engine/types.h"
#include <functional>

namespace voxeng::physics {

constexpr float GRAVITY = 28.0f;
constexpr float TERMINAL_VELOCITY = 50.0f;
constexpr float MAX_STEP_DT = 0.02f; // TERMINAL_VELOCITY * MAX_STEP_DT = 1 block max per step

/// physical state of an entity, kept between steps.
struct Body {
    Vec3f vel = {0.0f, 0.0f, 0.0f};
    bool on_ground = false;
    bool gravity = true;
};

/// context struct needed for operations on entities.
struct PhysicsCtx {
    /// this method should return whether a voxel is solid or not. unloaded chunk's voxels are considered solid.
    std::function<bool(Vec3i)> isSolid;
};

/**
* @brief advances an entity by dt seconds (gravity, velocity and collisions, one axis at a time).
*
* @param pos the position of the entity (min corner of its box), updated in place
* @param body the physical state of the entity, updated in place
* @param size the size of the entity (needed to determine collisions)
* @param dt the time step in seconds
* @param ctx the physics context
*/
void step(WorldCoord& pos, Body& body, const Vec3f& size, float dt, const PhysicsCtx& ctx);

/// makes the entity jump to the given height if it is on the ground. returns whether it jumped.
bool jump(Body& body, float height);

}
