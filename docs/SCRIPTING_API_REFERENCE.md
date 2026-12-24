# Lua Scripting API Reference

Reference for Lua scripting in the voxel engine (commands; entity behaviors are not yet exposed to Lua).

## Loading & Environment

Scripts are loaded from a directory via `Server::loadCommandsFromDir(dir)`. Every `.lua` file directly inside `dir` (non-recursive) is executed at load time.

- **Available standard libraries**: `base`, `math`, `string`, `table` (`io`, `os`, `package`, and `debug` are disabled).
- **Error handling**: syntax/load errors are printed to `stderr`. Runtime errors inside a command callback are caught and sent to the client via `ctx:error`.

---

## Defining Commands

```lua
register_command(name, function(args, ctx)
    -- command logic
end)
```

| Parameter | Type | Description |
|---|---|---|
| `name` | `string` | Command name. A leading `/` is optional and added automatically if omitted (e.g. `"cow2"` and `"/cow2"` both register `/cow2`). Re-registering an existing name overwrites it. |
| `args` | `string[]` | 1-indexed Lua table of space-separated arguments following the command name (`#args` for count). |
| `ctx` | `CommandContext` | Context for the command invocation. |

---

## `CommandContext` (`ctx`)

Cannot be constructed from Lua.

### Properties

| Property | Type | Access | Description |
|---|---|---|---|
| `ctx.world` | `World` | read-only | Active server world instance. |
| `ctx.uuid` | `integer` | read-only | `UserID` of the player who invoked the command. |

### Methods

```lua
-- Returns the invoking player's world position, or nil if the player entity is not found.
local pos = ctx:player_pos() -- -> Vec3 | nil

-- Sends a chat message back to clients.
ctx:log(message) -- message: string

-- Sends a CommandError event back to clients.
ctx:error(message) -- message: string
```

---

## `World` (`ctx.world`)

Cannot be constructed from Lua.

### Methods

```lua
-- Spawns an entity at pos and returns an Entity handle.
-- model_name resolves to assets/models/<model_name>.obj (built-in: "cow", "teapot", "conveyor").
local entity = ctx.world:spawn_entity(model_name, pos) -- (string, Vec3) -> Entity

-- Returns the VoxelType at world position pos (air if the chunk is unloaded or out of bounds).
-- Note: VoxelType fields/methods are not yet bound to Lua.
local voxel = ctx.world:get_voxel(pos) -- (Vec3) -> VoxelType

-- Sets the voxel at world position pos to voxel_id (0-255), syncs to clients,
-- and returns the previous VoxelID (or 0 if out of bounds / unloaded / invalid ID).
local prev_id = ctx.world:set_voxel(pos, voxel_id) -- (Vec3, integer) -> integer
```

> **Bounds note**: Chunks span `16 × 16 × 16` voxels (`y` in `[0, 15]`). Reading or writing outside loaded chunks or valid `y` bounds logs a warning and has no effect.

---

## `Entity`

Handle to a spawned entity, returned by `world:spawn_entity`. Cannot be constructed from Lua.

### Properties

| Property | Type | Access | Description |
|---|---|---|---|
| `entity.speed` | `Vec3` | read/write | Entity velocity (`Vec3(0, 0, 0)` if not set). Assigning a `Vec3` adds or replaces the entity's `Velocity` component. |

---

## `Vec3`

3D floating-point vector (`Vec3f`).

### Constructors

```lua
local zero = Vec3.new()          -- (0, 0, 0)
local pos  = Vec3.new(1, 2, 3)   -- (1.0, 2.0, 3.0)
```

*(Calling `Vec3()` / `Vec3(x, y, z)` directly is also supported.)*

### Fields & Operators

| Member | Type / Result | Description |
|---|---|---|
| `v.x`, `v.y`, `v.z` | `number` | Read/write float components. |
| `v1 + v2` | `Vec3` | Component-wise addition. |
| `v1 - v2` | `Vec3` | Component-wise subtraction. |
| `v * scalar` | `Vec3` | Scalar multiplication (`Vec3` on left, `number` on right). |
| `tostring(v)` | `string` | Formatted as `"(x, y, z)"`. |

---

## Default Voxel IDs

ID `0` is always `air`. Custom worlds may override this list, but the default `DEFAULT_VOXEL_TYPES` are:

| ID | Name | Solid | Transparent |
|---:|---|---|---|
| `0` | `air` | no | yes |
| `1` | `gravel` | yes | no |
| `2` | `dirt` | yes | no |
| `3` | `stone` | yes | no |
| `4` | `sand` | yes | no |
| `5` | `grass` | yes | no |
| `6` | `wood` | yes | no |
| `7` | `leaves` | yes | no |
| `8` | `water` | no | yes |
| `9` | `brick` | yes | no |
| `10` | `glass` | yes | yes |

---

## Examples

```lua
-- Usage: /cow2
register_command("cow2", function(args, ctx)
    local pos = ctx:player_pos()
    if not pos then
        ctx:error("Player position unavailable.")
        return
    end

    local cow = ctx.world:spawn_entity("cow", pos)
    cow.speed = Vec3.new(10, 0, 0)
    ctx:log("Spawned cow at " .. tostring(pos))
end)

-- Usage: /pillar <height> [voxel_id]
register_command("pillar", function(args, ctx)
    local height = tonumber(args[1])
    local voxel_id = tonumber(args[2]) or 3 -- default: stone
    if not height or height < 1 then
        ctx:error("Usage: /pillar <height> [voxel_id]")
        return
    end

    local pos = ctx:player_pos()
    if not pos then
        ctx:error("Player position unavailable.")
        return
    end

    for dy = 0, height - 1 do
        ctx.world:set_voxel(pos + Vec3.new(0, dy, 0), voxel_id)
    end
    ctx:log("Built pillar of height " .. height .. " at " .. tostring(pos))
end)
```
