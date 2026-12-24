#include "scripting/lua_engine.h"
#include "entt/entity/fwd.hpp"
#include "voxel_engine/math_utils.h"
#include "voxel_engine/server/command_registry.h"
#include "voxel_engine/server/entity_components.h"
#include "voxel_engine/server/world.h"
#include <sol/property.hpp>
#include <sol/raii.hpp>
#include <sol/sol.hpp>
#include <sol/state_view.hpp>
#include <tuple>
#include <utility>

struct LuaEntity {
    entt::handle handle;

    Vec3f get_speed() {
        auto vel = handle.try_get<voxeng::server::Velocity>();
        return vel != nullptr ? vel->vel : Vec3f{0.0f, 0.0f, 0.0f};
    }

    void set_speed(Vec3f new_speed) {
        handle.emplace_or_replace<voxeng::server::Velocity>(voxeng::server::Velocity{new_speed});
    }
};


//TODO: remove this or use this
template <typename T, typename Tuple>
auto make_usertype_from_tuple(sol::state_view lua, Tuple&& fields) {
    return std::apply([&](auto&&... xs) {
        // crazy stuff
        return lua.new_usertype<T>(std::forward<decltype(xs)>(xs)...);
    }, std::forward<Tuple>(fields));

}

voxeng::server::LuaEngine::LuaEngine() {
    m_lua.open_libraries(
        sol::lib::base,
        sol::lib::math,
        sol::lib::string,
        sol::lib::table
    );

    m_lua.new_usertype<Vec3f>(
        "Vec3", 
        sol::constructors<Vec3f(), Vec3f(float, float, float)>(),
        "x",
        &Vec3f::x,
        "y",
        &Vec3f::y,
        "z",
        &Vec3f::z,
        sol::meta_function::addition,
        &Vec3f::operator+,
        sol::meta_function::subtraction,
        &Vec3f::operator-,
        sol::meta_function::multiplication,
        &Vec3f::operator*,
        sol::meta_function::to_string,
        [](const Vec3f& v) {
            return "(" + std::to_string(v.x) + ", " + std::to_string(v.y) + ", " + std::to_string(v.z) + ")";
        }
    );

    m_lua.new_usertype<World>(
        "World",
        sol::no_constructor,
        "spawn_entity",
        [](World& w, const std::string& model, Vec3f pos) {
            return LuaEntity{w.spawnEntity(model, pos)};
        },
        "get_voxel",
        &World::getVoxel,
        "set_voxel",
        &World::setVoxel
    );

    m_lua.new_usertype<CommandContext>(
        "CommandContext",
        sol::no_constructor,
        "world",
        sol::property([](CommandContext& c) -> World& { return c.world; }),
        "uuid",
        sol::readonly(&CommandContext::uuid),
        "player_pos",
        &CommandContext::playerPosition,
        "log",
        [](CommandContext& c, const std::string& msg) { c.log(msg); },
        "error",
        [](CommandContext& c, const std::string& msg) { c.error(msg); }
    );

    m_lua.new_usertype<LuaEntity>(
        "Entity",
        sol::no_constructor,
        "speed",
        sol::property(&LuaEntity::get_speed, &LuaEntity::set_speed)
    );


}


void voxeng::server::LuaEngine::bindRegisterCommands(CommandRegistry& registry) {
    m_lua.set_function(
        "register_command",
        [&registry](std::string name, sol::protected_function fn) {
            if (name.empty() || name[0] != COMMAND_PREFIX) {
                name.insert(name.begin(), COMMAND_PREFIX);
            }
            registry.registerCommand(
                name,
                [fn = std::move(fn)](
                    const std::vector<std::string>& args,
                    CommandContext& ctx
                ) {
                    sol::protected_function_result res = fn(sol::as_table(args), std::ref(ctx));
                    if (!res.valid()) {
                        sol::error err = res;
                        ctx.error(std::string("<lua> error : ") + err.what());
                    }
                });
        });
}

void voxeng::server::LuaEngine::loadCommandsFromDir(const std::filesystem::path& dir) {
    if (!std::filesystem::exists(dir)) {
        std::cerr << "<voxeng::lua> Scripts dir not found: " << std::filesystem::absolute(dir) << "\n";
        return;
    }

    for (const auto& entry : std::filesystem::directory_iterator(dir)) {
        if (entry.path().extension() != ".lua") continue;
        auto res = m_lua.safe_script_file(entry.path().string(), sol::script_pass_on_error);
        if (!res.valid()) {
            sol::error err = res;
            std::cerr << "<voxeng::lua> Failed to load " << entry.path() << ": " << err.what() << "\n";
        }
    }
}
