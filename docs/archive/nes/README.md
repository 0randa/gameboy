# NES archive

The NES emulator this repository started as, archived on 2026-12-06 when the project became a Game Boy emulator. Read-only: not Game Boy progress, and not built.

| Path | What it is |
|---|---|
| `src/` | iNES header parser (step 1), as it was in the working tree, including uncommitted changes |
| `uncommitted-changes.patch` | Those uncommitted changes as a diff against commit `17ca8d8` |
| `Makefile` | NES build (target `build/nes`; `debug` and `strict` variants) |
| `notes.md` | iNES notes, step-1 bug log, first ownership and bus notes (was `plan.md`) |
| `CLAUDE.md` | NES-era agent instructions and roadmap |
| `claude-settings.local.json.txt` | NES-era Claude Code command permissions |

Not archived:

- `nes-test-roms/`: a third-party copy of [christopherpow/nes-test-roms](https://github.com/christopherpow/nes-test-roms). Download it again if needed.
- `build/` and `a.out`: build output.

The committed NES history (`c80aedc`, `17ca8d8`) remains in Git.
