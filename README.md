# THE LAST SHOGUN — N64 First Playable Prototype

A native Nintendo 64 homebrew action-RPG prototype built in C with [libdragon](https://libdragon.dev/). The prototype is a side-on 2.5D gameplay slice: deliberately scoped to prove movement, combat, enemies, progression, and consequential dialogue before the project invests in a full third-person 3D renderer and art pipeline.

## Prototype status

- Native N64 C/libdragon project; the intended output is `THE_LAST_SHOGUN.z64`.
- Playable 320×240 scene with a scrolling 1,120-unit world and layered environment silhouettes.
- Player movement, jump physics, directional sword attacks, stamina-based guard, health, temporary invulnerability.
- Three ordinary enemies and a larger final Warden encounter, with pursuit, attack cooldowns, health, hit feedback, and XP rewards.
- Village survivor interaction and three mutually exclusive choices: spare, execute, or exile.
- Honor, village/clan reputation, cruelty, XP, leveling, branching epilogue title.
- Pause, restart, death, and victory states.
- Host-side unit tests and a GitHub Actions N64 build workflow.

**Honest limitation:** this is a playable 2D/2.5D blockout, not the originally envisioned 3D open-world game. It has no final character art, skeletal animation, 3D camera, music, sound effects, memory-card save, or finished future-era chapter. Those are subsequent milestones. The N64 ROM is produced by the build workflow; this source archive itself is not a precompiled ROM.

## Controls (N64 controller)

| Input | Action |
|---|---|
| D-pad left/right | Move and face direction |
| A | Jump; near the village survivor, open dialogue; in dialogue, continue |
| B | Sword slash; in dialogue, decline the request |
| Z | Guard (consumes stamina; reduces incoming damage to zero while active) |
| D-pad left/right | Choose the captive's fate |
| A | Confirm story choice |
| Start | Pause/resume; restart after death or ending |
| Z while paused | Restart chapter |

## Run the logic tests on a PC

Requires GCC or Clang:

```sh
./tools/run_tests.sh
```

## Build the N64 ROM

### GitHub Actions (recommended)

1. Create a GitHub repository and upload the contents of this folder to its root (not the enclosing parent folder).
2. Push to `main` or `master`.
3. Open **Actions** → **Test and build THE LAST SHOGUN (N64)**.
4. Wait for both `host-tests` and `n64-rom` jobs to pass.
5. Download the `THE_LAST_SHOGUN-N64-prototype` artifact. It contains the `.z64` ROM and debugging symbols.
6. Open the ROM in Ares or another N64 emulator. On real hardware, use a compatible flash cartridge.

You can also run `make` in an environment where libdragon is installed and `N64_INST` points to the SDK installation.

## Repository map

- `src/main.c` — game loop, input, scrolling world, rendering, enemies, combat, NPC interaction, menus and scene states.
- `src/game_state.c/.h` — portable RPG state, progression, damage, choices and epilogue selection.
- `tests/test_game_state.c` — host-side regression tests.
- `tools/run_tests.sh` — strict host compiler test runner.
- `.github/workflows/build-n64.yml` — test gate and N64 ROM build/artifact workflow.
- `docs/GAME_DESIGN.md` — vertical-slice narrative and design.
- `docs/TECHNICAL_PLAN.md` — engine scope and next technical milestones.

## Next milestone after this prototype

Replace the side-on blockout with a low-poly third-person 3D scene, free camera, ground collision, animated character models, and authored environmental geometry. Keep the gameplay/state code portable so the combat and story systems survive the renderer transition.
