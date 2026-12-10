# iOS SAMP sources

These files used to be text inside `.github/workflows/ios-spike.yml`. They are real source now; the workflow copies them where the build wants them.

| File | Goes to | What it is |
|---|---|---|
| `touch_ios.mm` | `port/linux/platform/touch_ios.mm` | touch controls, tap capture for selectable textdraws |
| `samp_net_ios.cpp` | `$RUNNER_TEMP/samp_net_ios.cpp` | network module (libsamp adapter glue, `samp_ios_*` C functions) |
| `SampGame.inc` | `src/Game/Core/SampGame.inc` | game-side code, `#include`d at the end of `Main.cpp` |

`tools/ios/samp_main_hooks.py` still edits `Main.cpp`, `Weapon.cpp`, `Events.cpp`, `TaskAttack.h` and `Streaming.h` at build time (hook lines and the include).
Compile errors now name these files and their real line numbers (`SampGame.inc:1234`).
