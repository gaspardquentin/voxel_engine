#pragma once


#include "voxel_engine/math_utils.h"
#include "voxel_engine/types.h"
#include <functional>
namespace voxeng::physics {

constexpr float EPSILON = 1e-4f;

/**
* @brief Returns whether the entity at position pos is colliding with some blocks in the world.
*
* @param pos the entity position in the world (min corner of its bounding box)
* @param size the size of the entity
* @param isSolid a function to call that returns whether a block at a specified position is solid or not.
*/
bool isColliding(const WorldCoord& pos, const Vec3f& size, const std::function<bool(Vec3i)>& isSolid);

}
