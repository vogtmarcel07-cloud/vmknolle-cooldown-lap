# Cool-down Lap (vmknolle.cooldown-lap)

Current version in this repository: **0.39.6** (code = current state, may be newer than the last release).

## Released packages
- `releases/0.38.5/`

## Licence
**All rights reserved** - vmknolle Addon License 1.1 (`LICENSE`): free to download, install and play privately (videos and
streams included) - **only with the official Swofty Launcher** (no other launchers, loaders or clones). Re-uploading, sharing, modifying, reusing the code and any commercial use only with the author's written
permission - ask in the issues of this repository. Versions released before 2026-12-02 stay under the MIT License (their
LICENSE file is kept in `releases/`). Not affiliated with Electronic Arts, Codemasters, Formula One or Swofty.


## Build
Build: `./build.sh` (zig 0.15, x86_64-windows-gnu) -> `native/*.dll`; the Swofty SDK headers are in `include/swofty/` (MIT, see THIRD_PARTY_NOTICES.md).

---

# Cool-down Lap

After the chequered flag the player keeps the car and drives a cool-down lap into parc ferme. The AI top 3 park in
parc ferme too, with 1/2/3 boards in front of the cars.

## Options
- Cool-down lap on/off, at most N seconds, ends at parc ferme / pit lane / after the time.
- AI top 3 park in parc ferme; parc ferme marking (prototype).

**Requires:** F1 25 (Steam), Swofty Launcher 1.6.10 or newer. Works with the launcher's own bindings, no test bindings needed. Tested in Grand Prix mode.

By vmknolle. MIT licence.
