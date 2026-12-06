my understanding:

the nes file is in iNES format.

the header is 16 bytes

# header

bytes 0-3 will be NES then followed by MS-DOS end-of-file

byte 4 tells the program size in 16KB blocks. PRG ROM means program code.

byte 5 is CHR ROM in 8 KB blocks. so its the size of the visual tile art

bytes 6-7 is the hardware layout. (dw about this now)

bytes 8-15 is just extra settings and padding

# trainer


# PRG Rom data
16384 * x bytes
we get x from byte 4

# CHR ROM data
8192 * y bytes
we get y from byte 5

# Flags 6 (byte 6)

```
76543210
||||||||
|||||||+- Nametable arrangement: 0: vertical arrangement ("horizontal mirrored") (CIRAM A10 = PPU A11)
|||||||                          1: horizontal arrangement ("vertically mirrored") (CIRAM A10 = PPU A10)
||||||+-- 1: Cartridge contains battery-backed PRG RAM ($6000-7FFF) or other persistent memory
|||||+--- 1: 512-byte trainer at $7000-$71FF (stored before PRG data)
||||+---- 1: Alternative nametable layout
++++----- Lower nybble of mapper number
```

| Bit(s) | Meaning | My notes |
|---|---|---|
| 7–4 | Lower nybble of the mapper number | wtf is a mapper? it's extra memory in hardware that the console can use when it runs out. |
| 3 | Alternative nametable layout | wtf does this mean? |
| 2 | 512-byte trainer at `$7000-$71FF` (stored before PRG data) | |
| 1 | Cartridge contains battery-backed PRG RAM (`$6000-$7FFF`) or other persistent memory | |
| 0 | Nametable arrangement | 0 is vertical and 1 is horizontal |

# Flags 7 (byte 7)

```
76543210
||||||||
|||||||+- VS Unisystem
||||||+-- PlayChoice-10 (8 KB of Hint Screen data stored after CHR data)
||||++--- If equal to 2, flags 8-15 are in NES 2.0 format
++++----- Upper nybble of mapper number
```

| Bit(s) | Meaning | My notes |
|---|---|---|
| 7–4 | Upper nybble of the mapper number | |
| 3–2 | If equal to 2, flags 8–15 are in NES 2.0 format | so flags 8-15 depend on bit 3 |
| 1 | PlayChoice-10 | idk, dw about it now, assume it's 0 |
| 0 | VS Unisystem | idk, dw about it now, assume it's 0 |


# PlayChoice INST-ROM, if present (0 or 8192 bytes)


# PlayChoice PROM, if present (16 bytes Data, 16bytes CounterOut)


# Step 1 bug log: what broke and how I fixed it

| # | What broke | Why | My fix |
|---|---|---|---|
| 1 | Hex printed as letters (`N`, `E`, `S`) | `cout` prints a `char` as a character, and `std::hex` only affects numbers | `static_cast<unsigned>` before printing |
| 2 | Bytes above 127 would print as `ffffff80` | `char` is signed on macOS | Buffer changed to `uint8_t`. `read` wanted a `char*`, so `reinterpret_cast`. First attempt cast to `char` instead of `char*`, then fixed. |
| 3 | PRG size read as `1a` (26) | Off by one: `buffer[3]` is the end of the `NES` signature | `buffer[4]`, times 16 KB, printed in decimal |
| 4 | `/dev/null` and directories aborted the program | `file_size` throws on anything that isn't a regular file, and nothing caught it | try/catch. Two follow-up bugs: wrong exception name (`std::filesystem::` missing), and `size`/`buffer` vanishing at the end of the `try` block (block scope) |
| 5 | Shell prompt on the same line as error messages | No `\n` at the end of the messages | Added newlines |

Skipped on purpose: missing includes in `cartridge.h`. It builds today, so I dropped it.

New C++ ideas I picked up: pointer types, `static_cast` vs `reinterpret_cast`, signed `char`, exceptions, block scope.



Ownership:

- RAM
    - contains the size of the program, and all of the instructions?
    - no program code lives here. it just holds the game's variables like the score, positions and timers and a stack.
- cartridge
    - contains all the game data
    - holds the game itself
- CPU
    - it basically fetches, decodes and executes data from the PRG ROM and advances the program counter

The main owns all three of these components because all three are needed for the entire lifetime the emulator runs.


The Bus:
The CPU either holds a pointer to the bus as a paramater, or it's passed in.
Would you keep it as a member or parameter?
Things to consider:
1. How many places its called at


The Bus owns the ram