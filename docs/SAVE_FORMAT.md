# Campaign persistence
Version 1 text snapshots: BIODEPTH header, room and campaign flags, two player records, three room enemy and pickup records, END marker.
Manual slot: manual.sav (F5/F9). Checkpoint slot: checkpoint.sav (Continue and team defeat).
Snapshots intentionally exclude active projectiles, AI memory, animation and transient cooldowns.
Loading validates file size, version, ranges, room counts, positions and terminator before replacing live state.
## Pending regression checks
- Save and restore both players with different weapons and inventory.
- Revisit cleared rooms and verify loot stays collected.
- Reject truncated files, unknown versions and invalid enum values without changing live state.
- Verify repeated checkpoint replacement on Windows.
- Verify recovery after team defeat and new game reset.
- Verify save and load during split-screen.
No build or runtime tests have been executed.
