# Save export / import (mod menu page "Saves", 2026-12-20)

Taken over from the Radiant Dawn port (`port/rvl-extra/savetransfer.cpp`) and fitted to the
GameCube memory card. Code: `port/dol-extra/savetransfer.cpp`; the page in `gamemenu.cpp`
(main page > Saves), a "Saves" header in the Advanced View (`mods.cpp`), the file chooser
`fe9_choose_save_file` in `app_mac.cpp`, the restart `fe9_restart_game` in `modbuild.cpp`.

## The file

All saves of the game are one memory card file, `FIREEMBLEM8J` of game GFEE / maker 01
(19 blocks, the save slots inside it: docs/port/P6_CARD.md). The port keeps it as the
Dolphin-compatible `01-GFEE-FIREEMBLEM8J.gci` in the card folder (`fe9_card_dir()`, Mac:
`~/Library/Application Support/FE9Port/card_a`). So everything is moved as that one file: there
is no per-slot transfer (the slots are not independent save files of the game).

## The page

- a line with the current saves: slots in use and the date of the newest one;
- **Export Saves...**: a folder chooser, then a new folder `Path of Radiance Saves <date time>`
  with the .gci in it. Dolphin: Tools > Memory Card Manager > Import, or copy it into a GCI
  folder (`GC/USA/Card A/`).
- **Import Saves...**: a file chooser for a `.gci` (exported here, from Dolphin's Memory Card
  Manager, or out of a GCI folder) or a memory card image `.raw` / `.gcp` (Dolphin's
  `MemoryCardA.USA.raw`, a dump of a real card: the game's file is taken out of it through the
  directory and block map, the newer copy of each). `.gcs` / `.sav` are refused with a hint
  (convert them in Dolphin).
- **Import from Dolphin**: shown when Dolphin's card A on this computer holds a save of the game
  (GCI folder `GC/USA/Card A/` or `GC/MemoryCardA.USA.raw` in Dolphin's user folder: Mac
  `~/Library/Application Support/Dolphin`, Windows `%APPDATA%/Dolphin Emulator` or
  `Documents/Dolphin Emulator`, Linux `~/.local/share/dolphin-emu`, `~/.dolphin-emu`, Flatpak).
- **Show Backups / Show Save Folder** in Finder / Explorer / the file manager.

An import is checked first (game GFEE01, file name, size = header + blocks, at least one slot
with the save magic). The page then shows what will be imported (slots, newest date) with
**Import and Restart** / **Cancel**. Import: every .gci of the card folder is copied to
`<card folder>_backups/<date-time>-import/` (the folder of the card layer's own backups; the
import stops when that fails), the game's old file is removed, the new one written through a
temporary name and renamed, and the game restarts (the card layer keeps the card in memory; the
game reads its saves at the start).

## Tests

`FE9_SAVES_AT=F:cmd[;F:cmd]` runs at frame F `export:DIR`, `import:PATH` (the page then asks) or
`confirm`; `FE9_SAVES_NO_RESTART=1` ends the run after an import instead of restarting.

Mac, 2026-12-20, offscreen: export (folder + .gci byte-identical to the card's file), import of a
non-save (refused with a message), import of a memory card image made from a real save (the file
taken out byte-identical except the card's start-block field, backup folder written, run ended
at the restart), page screenshots (normal and the confirmation).

Windows 11, 2026-12-20, in a window with a test card: both file dialogs (open, cancel, a path with
umlauts), export byte-identical, the confirmation page and its Cancel, "Import and Restart" with
backup and the real restart, for a picked .gci and for the Dolphin button (a test save under a test
`%APPDATA%`). Not tested there: .raw images.

Linux, 2026-12-20 (KDE, AppImage, virtual controller): export and import through the page with the
kdialog choosers (the choice itself answered by a script), export byte-identical, backup written,
the game really restarts after "Import and Restart" and has the imported save. zenity not tested.
