#pragma once

#include <entt/entity/handle.hpp>
#include "voxel_engine/server/entity_components.h"
#include "voxel_engine/server/world.h"
#include "voxel_engine/types.h"
#include <string>
#include <vector>
#include <functional>
#include <unordered_map>

#define COMMAND_PREFIX '/'

namespace voxeng::server {

struct CommandContext {
    World& world;
    UserID uuid;
    std::function<void(const std::string& message)> error;
    std::function<void(const std::string& message)> log;

    inline entt::handle player() const {
        return world.getPlayer(uuid);
    }

    std::optional<WorldCoord> playerPosition() const {
        if (auto p = player()) {
            return p.get<Position>().pos;
        }

        return std::nullopt;
    }
};

using CommandHandler = std::function<void(const std::vector<std::string>& args, CommandContext& ctx)>;

class CommandRegistry {
public:
    void registerCommand(const std::string& name, CommandHandler handler);
    bool tryExecute(const std::string& input, CommandContext& ctx);

private:
    std::unordered_map<std::string, CommandHandler> m_commands;
};


}
