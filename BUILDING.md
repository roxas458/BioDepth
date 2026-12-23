# Building BioDepth

Status: 0.2.0 development, compilation not yet validated.

Requirements: Visual Studio 2022 with Desktop development with C++, Git, CMake 3.16 or newer, internet access for raylib 5.5.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
.\build\Release\BioDepth.exe
```

Debug: use --config Debug instead.

## Controls
Player 1: WASD, mouse, Space, left mouse fire, right mouse plasmid, R reload, Q switch plasmid, E interact.
F2 toggles local split screen after activating the companion.
Player 2: arrows, right Ctrl fire, right Shift jump, numpad 0 reload, numpad 1 plasmid; alternatively gamepad 0.

## Validation checklist
- Configure and compile Debug and Release.
- Verify room transitions and persistent enemy state.
- Verify projectile collisions, jumping, ammo and EVE.
- Verify companion AI and split screen.
- Verify both player health values and enemy targeting.

No automatic build workflow is enabled by this change.
