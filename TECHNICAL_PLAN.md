# Technical plan

## Current implementation

- Platform: Nintendo 64.
- SDK: libdragon preview branch, C.
- Display: 320×240, 16-bit color, double-buffered.
- Rendering: libdragon 2D graphics primitives and bitmap text; layered silhouettes provide a depth cue.
- Simulation: fixed-step frame update, integer movement/physics, small fixed enemy array.
- State: portable `GameState` module isolated from libdragon so progression and branching logic can be host-tested.
- Build: `make` using the installed libdragon `n64.mk`; GitHub Actions builds in the official libdragon Docker environment.

## Current prototype systems

- World scrolling and three named environment zones.
- Player movement, jump arc, facing, slash cooldown, guard stamina, damage and temporary invulnerability.
- Enemy pursuit and attack cooldowns; normal patrols and a Warden with a larger health pool.
- NPC dialogue, one-time branching choice, reputation and honor changes.
- XP thresholds, leveling, stat growth, death, pause, restart and ending state.

## Known limitations

This is a side-on 2.5D blockout, not the intended third-person 3D game. Geometry is procedural rectangles, character animation is not present, enemy behavior is intentionally simple, and the build has no audio, memory-card save, asset filesystem, or futuristic chapter. The GitHub Actions workflow is the authoritative MIPS/N64 compiler check; a host syntax check cannot prove the ROM links or runs correctly on hardware.

## Next engineering milestones

1. Produce and run the `.z64` artifact in Ares; verify controller mappings and rendering on the actual libdragon preview toolchain.
2. Introduce a small third-person 3D test room with a free camera, floor mesh, collision, and depth-sorted world objects.
3. Replace placeholder rectangles with low-poly player, patrol, NPC, and Warden models; add skeletal animation or authored frame animation.
4. Split input, simulation, combat, dialogue, scene management, and rendering into independent modules.
5. Add audio, environmental ambience, particle effects, fog, water, and weather within N64 memory and fill-rate limits.
6. Add a save system using supported Controller Pak / flash-cart storage, with versioned save data and corruption checks.
7. Build the future-era chapter and connect its narrative reveal to the player's accumulated choices.

## Performance and memory principles

Keep entity counts bounded, avoid per-frame heap allocation, use compact integer state, stream or stage assets by area, and profile on an emulator and real hardware before increasing geometry, texture sizes, or effects. Favor stable frame pacing over visual complexity.
