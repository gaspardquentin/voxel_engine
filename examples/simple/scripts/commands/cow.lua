register_command("cow2", function(args, ctx)
	local cow = ctx.world:spawn_entity("cow", ctx:player_pos())
	ctx:log("Spawned cow at : " .. tostring(ctx:player_pos()))

	cow.speed = Vec3.new(10, 0, 0)
end)
