# MAP: VEHGMX_V1 (libsamp ba17472, reimpl/src/runtime_bridge.c:37122-37127)

Call chain: 37859 -> 37347 -> 37362 game_session_reset_to_preconnect_compat. Port base 2b74e3f8.
Port path: samp_net_ios.cpp pushes camera command kind 8 on a new game_mode_restart_seq; SampGame.inc consumes it.

| libsamp line | statement | SampGame.inc line | status |
|---|---|---|---|
| 37122 | `(void)gta_script_command_compat(0x04BBu, "i", 0);` | 4046 | SAME behavior via engine (script7.cpp:233-237), ADAPT |
| 37122 | `(void)gta_script_command_compat(0x04BBu, "i", 0);` | 4047 | ADAPT, second half of 04BB |
| 37123 | `if (reset_ped != 0u) {` | - | SKIPPED: `me` is already dereferenced by the kind 9 path |
| 37124 | `(void)gta_script_command_compat(0x0860u, "ii", SAMP_GTA_ACTOR_LOCAL_ID, 0);` | 4048 | ADAPT script11.cpp:976-979 |
| 37124 | `(void)gta_script_command_compat(0x0860u, "ii", SAMP_GTA_ACTOR_LOCAL_ID, 0);` | 4049 | ADAPT script11.cpp:981-983 |
| 37124 | `(void)gta_script_command_compat(0x0860u, "ii", SAMP_GTA_ACTOR_LOCAL_ID, 0);` | 4050 | ADAPT script11.cpp:984-988 |
| 37127 | `g_runtime.raknet_interior = 0u;` | - | SKIPPED: probe reset clears saw_interior, samp_ios_interior() returns -1 |

## PORT-ONLY

| block | purpose | verification |
|---|---|---|
| `restart: area reset was=` crumb (kind 8) | shows whether the area was stale at restart | device log |
| `veh hidden:` block in SampVehicles | logs a created vehicle that the renderer culls (Renderer.cpp:900), once per change | device log |

Unverified: that the user's round end is a gamemode restart, and that the area was nonzero then. No device log.
