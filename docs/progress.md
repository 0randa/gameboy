# Progress

- Last updated: 2026-12-06 (Sydney)
- Status: repository transition from NES done. Game Boy milestone 1 not started.

## Milestones

Hardware reference: [Pan Docs](https://gbdev.io/pandocs/). DMG only; no GBC, audio fidelity or cycle accuracy at first.

| # | Milestone | Done when | Status |
|---|---|---|---|
| 1 | CPU registers, flags, instruction decode and timing | Own unit tests for registers, flags and a first set of instructions pass | not started |
| 2 | Memory bus and cartridge loading | CPU validation test ROMs pass | not started |
| 3 | Timers, interrupts, background PPU rendering | Relevant test ROMs pass; a test ROM's output is visible | not started |
| 4 | Joypad and display frontend | A simple game (e.g. Tetris) is playable | not started |
| 5 | Cartridge banking (Pokémon Red's MBC), external RAM, saves | Saves persist across restarts | not started |
| 6 | Pokémon Red | Boots, starter obtained, Brock defeated, save reloads; later a full playthrough | not started |
| 7 | Optional: audio, timing accuracy, compatibility, profiling | — | not started |

## Test results

None yet.

## Knowledge gaps found while building

None yet.

## Transition from NES: done (2026-12-06)

- Archived to `docs/archive/nes/` (index in its `README.md`): `src/` including uncommitted changes (plus `uncommitted-changes.patch` against `17ca8d8`), `Makefile`, `plan.md` (as `notes.md`), the NES `CLAUDE.md`, NES Claude Code permissions.
- Check: every archived file byte-identical to its original (`cmp`); the patch reverse-applied cleanly against the working tree; the archived source compiled (`c++ -std=c++20 -Wall -Wextra -Wpedantic -fsyntax-only`).
- Then removed: `src/`, `plan.md`, `Makefile`, `build/`, `a.out`, `nes-test-roms/` (third-party copy of christopherpow/nes-test-roms, not archived).
- Updated: `README.md` (Game Boy), `.gitignore` (ROM, save and boot-ROM patterns; dropped NES and CMake `Makefile` entries; `CLAUDE.md` no longer ignored), `.vscode/c_cpp_properties.json` (C++20, `clang++`), `.claude/settings.local.json` (NES entries removed), the NES line in `AGENTS.md`.
- Unchanged: Git history (NES commits `c80aedc`, `17ca8d8`); remote still `github.com/0randa/NES`. Nothing committed yet.

## Next task

Milestone 1: read Pan Docs "CPU Registers and Flags", and answer the first design question (pending): how do you want to model the 8-bit registers that also pair into 16-bit registers (AF, BC, DE, HL), and what must stay true about AF's low bits?
