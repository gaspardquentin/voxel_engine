#pragma once

#include "voxel_engine/server/command_registry.h"
#include <filesystem>
#include <sol/state.hpp>

namespace voxeng::server {

class LuaEngine {
   sol::state m_lua;

public:
   LuaEngine();
   void bindRegisterCommands(CommandRegistry& registry);
   void loadCommandsFromDir(const std::filesystem::path& dir);

};

}
