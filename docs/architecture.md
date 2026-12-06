# Architecture decisions

Decisions I have made, newest last. Each entry: the decision, why, alternatives considered, and the Pan Docs section it relies on. Proposals stay in chat until decided.

## Decided

- **Target:** monochrome DMG only. Why: Pokémon Red runs on it, and it keeps the first version small.
- **Language and build:** C++20, learning build with ASan and UBSan (flags in `AGENTS.md`).
- **Repository:** convert the NES repository in place (2026-12-06). Why: keeps the Git history. NES code and notes archived read-only in `docs/archive/nes/`, not built on. Remote rename deferred.

## Open questions

- Build system: keep a Makefile or move to CMake; how tests are built and run.
- Frontend library for the display and input.
- Component ownership and wiring: what owns memory, cartridge, PPU and timers, and how the CPU reaches them.
