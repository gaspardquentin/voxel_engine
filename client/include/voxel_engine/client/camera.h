#pragma once

// This code was made following LearnOpenGL course.
// you can find it here: https://learnopengl.com/Getting-started/Camera


#include "voxel_engine/math_utils.h"
#include <voxel_engine/config.h>

#ifdef RENDERING_OPENGL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#endif

namespace voxeng::client {

enum Movement { FORWARD, BACKWARD, LEFT, RIGHT, UP, DOWN };

using namespace voxeng::math;

class Camera {
  // cam attributes
  Vec3f m_pos;
  Vec3f m_right;
  Vec3f m_world_up;
  Vec3f m_up;
  Vec3f m_front; //TODO: use this
  // euleur angles
  float m_yaw = DEFAULT_CAM_YAW;
  float m_pitch = DEFAULT_CAM_PITCH;
  // cam options
  float m_movement_speed = CAMERA_MOV_SPEED;
  float m_mouse_sensitivity = MOUSE_SENSITIVITY; //TODO: maybe move this in voxelengine parameter (runtime)
  float m_zoom = CAMERA_DEFAULT_ZOOM;

  unsigned int m_screen_width;
  unsigned int m_screen_height;

  void updateCameraVectors()
  {
    Vec3f front{};
    front.x = cos(deg_to_rad(m_yaw)) * cos(deg_to_rad(m_pitch));
    front.y = sin(deg_to_rad(m_pitch));
    front.z = sin(deg_to_rad(m_yaw)) * cos(deg_to_rad(m_pitch));
    m_front = Vec3f::normalize(front);
    // also re-calculate the Right and Up vector
    m_right = Vec3f::normalize(Vec3f::cross(m_front, m_world_up));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
    m_up    = Vec3f::normalize(Vec3f::cross(m_right, m_front));
  }

public:
  Camera(Vec3f position, unsigned int width, unsigned int height): 
    m_pos(position),
    m_world_up({0.0f, 1.0f, 0.0f}),
    m_screen_width(width),
    m_screen_height(height) {
    updateCameraVectors();
  }

  void setViewportSize(unsigned int width, unsigned int height) {
    m_screen_width = width;
    m_screen_height = height;
  }

  unsigned int getWidth() const { return m_screen_width; }
  unsigned int getHeight() const { return m_screen_height; }

  #ifdef RENDERING_OPENGL
  glm::mat4 getViewMatrix() const
  {
    glm::vec3 pos(m_pos.x, m_pos.y, m_pos.z);
    glm::vec3 front(m_front.x, m_front.y, m_front.z);
    glm::vec3 up(m_up.x, m_up.y, m_up.z);
    return glm::lookAt(pos, pos + front, up);
  }

  glm::mat4 getProjectionMatrix() const {
    return glm::perspective(
      glm::radians(m_zoom),
      (float)m_screen_width / (float)m_screen_height,
      0.1f,
      3000.0f
    );
  }
  #endif

  void setMovementSpeed(float movement_speed) {
    m_movement_speed = movement_speed;
  }

  float getMovementSpeed() {
    return m_movement_speed;
  }

  /// direction (length 1, or zero when there is no input) for the given input, each between -1 and 1.
  /// flat: walking, the pitch is ignored and vertical is not used. Otherwise (flying) it follows the camera.
  Vec3f getMoveDirection(float forward, float strafe, float vertical, bool flat) const {
    Vec3f front = m_front;
    if (flat) {
      front.y = 0.0f;
    }

    Vec3f dir = Vec3f::normalize(front) * forward + m_right * strafe;
    if (!flat) {
      dir += m_world_up * vertical;
    }
    return Vec3f::normalize(dir);
  }

  void setPos(const Vec3f& pos) {
    m_pos = pos;
  }

  void processEulerMovement(float xoffset, float yoffset, bool constrain_pitch = true)
  {
    xoffset *= m_mouse_sensitivity;
    yoffset *= m_mouse_sensitivity;

    m_yaw   += xoffset;
    m_pitch += yoffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (constrain_pitch)
    {
      if (m_pitch > 89.0f)
        m_pitch = 89.0f;
      if (m_pitch < -89.0f)
        m_pitch = -89.0f;
    }

    // update Front, Right and Up Vectors using the updated Euler angles
    updateCameraVectors();
  }

  void processZoom(float yoffset) {
    m_zoom -= (float)yoffset;
    if (m_zoom < 1.0f)
      m_zoom = 1.0f;
    if (m_zoom > 80.0f)
      m_zoom = 80.0f;
  }

  float getZoom() const {
    return m_zoom;
  }

  Vec3f getPos() const {
    return m_pos;
  }

  Vec3f getFront() const {
    return m_front;
  }

};

}
