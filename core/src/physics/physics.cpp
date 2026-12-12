#include "voxel_engine/physics/physics.h"
#include "voxel_engine/physics/collision.h"
#include <algorithm>
#include <cmath>

namespace voxeng::physics {

void step(WorldCoord &pos, Body &body, const Vec3f &size, float dt, const PhysicsCtx &ctx) {
    dt = std::min(dt, MAX_STEP_DT);
    body.on_ground = false;
    if (body.gravity) {
        body.vel.y -= GRAVITY * dt;
        body.vel.y = std::max(body.vel.y, -TERMINAL_VELOCITY);
    }

    for (int axis = 0; axis < 3; ++axis) {
        WorldCoord next = pos;
        next[axis] += body.vel[axis] * dt;
        if (!isColliding(next, size, ctx.isSolid)) {
            pos = next;
        } else {
            if (axis == 1 && body.vel.y < 0) {
                pos.y = std::floor(next.y) + 1.0f;
                body.on_ground = true;
            }
            body.vel[axis] = 0;
        }
    }

}


bool jump(Body& body, float height) {
    if (!body.on_ground) {
        return false;
    }

    body.vel.y = std::sqrt(2 * GRAVITY * height);
    return true;
}


}
