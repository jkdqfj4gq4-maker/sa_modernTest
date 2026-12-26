# HANDOFF
- Feature: TPAD_V1 (PORT-ONLY, user ordered), replaces GYRO_V1. Patch: tpad_v1.patch.
- libsamp ba17472.
- Not done: iOS build, device test.
- FAIR_V1 (fair_v1.patch): NO_TEAM damage, driver drive-by weapon and fire key. Not built.
- Next: build, test on device; then resume ORDER OF WORK.

## DRVAIM_V1 (drvaim_v1.patch), base fb27d8a7, libsamp ba17472
- Feature: lone remote driver's drive-by can auto-aim at the local player. Replaces the unapplied HITME_V1; do not apply that one.
- Files: SampGame.inc, tools/ios/samp_main_hooks.py, LIBSAMP_LEDGER.md (row 16712), ledger_maps/drvaim_v1.md, HANDOFF.md.
- Checked: hook script runs on a copy of the base; patch applies to the base. Not built, not run on device.
- Next: build; test side shots from car and bike, forward shots from bike; look for `remote driver shoot`, `drvaim:`, `taken:`.

## DUCKFIX_V1 (duckfix_v1.patch), base fb39a830, libsamp ba17472
- Fix 01: remote crouch release and task recovery. Files: SampGame.inc, LIBSAMP_LEDGER.md (row 18437), ledger_maps/duckfix_v1.md, HANDOFF.md.
- Checked: stub model old vs new; patch applies to the base. Not built, not run on device.
- Next: build; with a second client test crouch, stand, crouch while being shot, car entry while crouched, jump while crouched; look for `remote_special:`, `remote_duck:`.

## RANIMGRP_V1 (ranimgrp_v1.patch), base 06f0f1fe, libsamp ba17472
- Fix 02: remote peds follow the server's use_cj_walk. Files: SampGame.inc, LIBSAMP_LEDGER.md (row 36147 note), ledger_maps/ranimgrp_v1.md, HANDOFF.md.
- Checked: patch applies to the base. Not built, not run on device.
- Next: build; compare remote walk on a server with CJ anims on and one with them off; send `cjwalk:` and `remote_animgrp:` lines.

## RDIRMOVE_V1 (rdirmove_v1.patch), base d43db51f, libsamp ba17472
- Fix 03: remote backward and sideways movement. Files: SampGame.inc, LIBSAMP_LEDGER.md (apply_onfoot_target row), ledger_maps/rdirmove_v1.md, HANDOFF.md.
- Checked: selection logic on a stub model; patch applies to the base. Not built, not run on device.
- Next: build; test aimed and unarmed back/left/right; look for `remote_dir:`.

## RDUCKWALK_V1 (rduckwalk_v1.patch), base 82dedb35, libsamp ba17472
- Fix 04: remote crouch walk and roll. Files: SampGame.inc, LIBSAMP_LEDGER.md (row 18437), ledger_maps/rduckwalk_v1.md, HANDOFF.md.
- Checked: stub model; patch applies to the base. Not built, not run on device.
- Next: build; test crouch idle, walk forward and back, roll, stand up during a roll, aim while crouched; look for `remote_duck:`.

## DRVAIM_V2 (drvaim_v2.patch), base fb6e6d7f, libsamp ba17472
- Feature: remote driver drive-by damage (still open). Files: SampGame.inc, LIBSAMP_LEDGER.md (row 16712), ledger_maps/drvaim_v2.md, HANDOFF.md.
- Checked: DRVAIM_V1 hook present in generated Weapon.cpp; patch applies to the base. Not built, not run on device.
- Next: build; stand beside a remote driver at under 10 m and get shot; send `drvshot:`, `drvaim:`, `taken:`, `remote driver shoot`.
- Read: hit=none/other with large miss = aim; org above about 2 = shot origin wrong; hit=me without `taken:` = damage path.

## VEHPLAY_V1 (vehplay_v1.patch), base 396bec20, libsamp ba17472
- Feature: high-ping remote vehicle jitter. Files: samp_veh_playback.h, SampGame.inc, samp_net_ios.cpp, tests/veh_playback_test.cpp, ledger, ledger_maps/vehplay_v1.md, HANDOFF.md.
- Checked: host test 0 failures; snippet type check; patch applies to the base. Not built for iOS, not run on device.
- Next: build; follow a remote car, bike, boat, aircraft and a truck with trailer at low and high ping; send `vehplay:` lines.
- Watch: tyres resisting the sideways correction, remote bike lean, parked-but-driven car settling, rammed car.

## STICKGATE_V1 (stickgate_v1.patch), base d6b06aac, libsamp ba17472
- Feature: surf pin could move the local player while the packet said "not surfing" with speed 0. Files: SampGame.inc, LIBSAMP_LEDGER.md (row 45647), ledger_maps/stickgate_v1.md, HANDOFF.md.
- Checked: host harness on the real SampStick/SampSurf text, 40 bad frames before, 0 after. Not built for iOS, not run on device. No kick log: link to the server kick NOT PROVEN.
- Next: build; surf, have the driver leave, surf a long vehicle; send `onfoot_sync:`, `surf:`, `stick:`, `vehplay:` lines around any kick and the server kick text.
- Open: vehplay snap=1 still moves a pinned player with the car.

## VEHGHOST_V1 (vehghost_v1.patch), base 4451c1c7, libsamp ba17472
- Feature: vehicle state with no driver. Files: SampGame.inc, samp_net_ios.cpp, LIBSAMP_LEDGER.md (rows 9420, 10167), ledger_maps/vehghost_v1.md, HANDOFF.md.
- Cause: the last used vehicle was never removed or recreated on foot (guard tested m_pMyVehicle only). The same `continue` also dropped all its later syncs.
- Cause 2: server SetVehicleHealth moved, re-headed and stopped an undriven vehicle.
- Checked: source; patch applies to the base. Not built, not run on device. No log: link to the ban not proven on device.
- Next: build; drive car A, exit, /respawn A from the server or go far and return; look for `vehicle DESTROY v=A`, `veh remove v=A`, `veh created v=A`, `send enter v=A`.
- Open: SET_POS / SET_Z_ANGLE on the vehicle you drive is still ignored until you leave it; stale unoccupied event is not cleared on CREATE.

## RPUPPET_V1 (rpuppet_v1.patch), base 1cffb286, libsamp ba17472
- Feature: remote ped AI interfering with network movement (skin anims, head turned while running, teleporting). Files: SampGame.inc, LIBSAMP_LEDGER.md (row 16037), ledger_maps/rpuppet_v1.md, HANDOFF.md.
- Checked: source; patch applies to the base. Not built, not run on device. No log: causes not proven on device.
- Next: build; watch a player run past, stop, leave a car, run again; send `remote_task:`, `remote_puppet:`, `cjwalk:`, `remote_animgrp:`, `remote_dir:`, `onfoot_err:` lines.
- Open: ped collision sidestep responses; local player still follows the server CJ flag.

## VEHGMX_V1 (vehgmx_v1.patch), base 2b74e3f8, libsamp ba17472
- Feature: vehicles invisible after a round ends. Files: SampGame.inc, LIBSAMP_LEDGER.md (row 37347 note), ledger_maps/vehgmx_v1.md, HANDOFF.md.
- Likely cause (source only): gamemode restart left CGame::currArea at the old interior; Renderer.cpp:900 culls vehicles of another area, not peds.
- Checked: patch applies to the base. Not built, not run on device.
- Next: build; play through a round end; send `restart: area reset`, `veh hidden:`, `interior: applied`, `gamemode_restart`, `vehicle CREATE`, `vehicle DESTROY`, `veh created`.
- Read: `was=0` or no `restart:` line = this was not the cause; `veh hidden:` gives the mismatching areas.
