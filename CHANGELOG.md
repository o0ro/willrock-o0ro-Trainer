# Changelog

v2.23 is the first public release. The versions before it were not published; they are listed here to show how the trainer developed. The dates are build dates.

## v2.25 – 2026-12-25

- Radar, arrow to the nearest enemy and enemy counter
- ESP for secrets
- Level statistics in the small HUD: time, run speed, kills, secrets, gold
- Arena waves: growing waves of enemies around the player, with supplies (single player only)
- Difficulty can be changed while playing (single player only)
- 9 saved positions per level, kept after a restart
- Fly/noclip no longer moves the player while the game is paused
- The trainer hides itself while the photo mode of the graphics mod (v0.34 or newer) runs
- The key menu also warns about F9 (screenshot key of the graphics mod)

## v2.24 – 2026-12-25

- Fixed: mouse buttons can now be assigned as keys (wheel click and side buttons, Mouse3 to Mouse5). The game takes the mouse exclusively, so Windows did not report these buttons to the trainer.

## v2.23 – 2026-12-25

First public release.

- New menu: categories on the left, functions with value and key on the right, usable with mouse or keyboard
- Menu size can be selected (automatic or 80–200 %)
- Functions sorted anew: "Combat & aimbot", one page for all spawning, "Settings"; the debug page is gone
- Fixed: stray pixels in the font of the small HUD

## Before the first public release

### v2.22 – 2026-12-25

- All keys can be changed in the menu, also with Shift or Ctrl; the menu warns if the game or the graphics mod already uses a key
- Damage to enemies can be changed with a key (x1, x2, x3, x5, x10)

### v2.21 – 2026-12-25

- New keys: teleport = F7, game speed = F8 (F1 and F2 are often quick save and quick load)

### v2.20 – 2026-12-25

- Game speed slider 0.1x–3x
- Teleport to the crosshair

### v2.19 – 2026-12-25

- Fixed a crash of the game: the load menu no longer crashes on a savegame that has no preview picture

### v2.18 – 2026-12-24

- Fixed: overlay, menu and all keys did not work because Windows reset the trainer's DirectDraw hooks

### v2.17 – 2026-12-24

- Real line-of-sight check: the aimbot only takes visible targets and aims at the part you can see
- ESP: enemies and items behind walls are grey

### v2.16 – 2026-11-22

- Slider for damage to enemies, x1–x10
- Small HUD: dark background, shows the difficulty

### v2.15 – 2026-11-22

- Position of the small HUD can be selected (6 places)
- Diskobolus moved to "Large enemies & bosses"

### v2.14 – 2026-11-22

- The menu opens in the middle of the screen and has a bigger font

### v2.13 – 2026-11-22

- Items can be spawned: health, armor, gold and treasures, weapons, ammo, power-ups
- Shift+F11 spawns the last item again

### v2.12 – 2026-11-22

- All files of the trainer are in their own folder `bin\wrtrainer\`; existing settings are taken over

### v2.11 – 2026-11-22

- Fixed: ESP boxes flickered

### v2.10 – 2026-11-22

- Fixed: ESP boxes were next to the enemies when the graphics mod was used (they still flickered until v2.11)
- Item ESP also works without enemy ESP

### v2.9 – 2026-11-22

- FPS limit and FOV slider removed; both are now in the [graphics mod](https://github.com/o0ro/willrock-o0ro-GFX)

### v2.8 – 2026-11-21

- Aimbot option: only targets within the ESP range

### v2.7.2 to v2.7.5 – 2026-11-21

- Fixed: crash after Alt+Tab (solved in v2.7.5)
- New log file `wrt_log.txt`

### v2.7.1 – 2026-11-21

- Fixed: the game froze when the spawn page was opened

### v2.7 – 2026-11-21

- Item ESP shows name and distance, like the enemy ESP
- Sliders for the ESP range of enemies and items
- F11 spawns the last enemy again
- Menu in German or English

### v2.6 – 2026-11-21

- The box offset of the harpy is set in the box editor and no longer belongs to the profiles

### v2.5 – 2026-11-21

- Menu divided into pages, with sliders
- Box editor for the ESP box sizes
- Profiles: save settings, load them automatically in a level or at game start
- Up to 10 enemies per click when spawning
- FOV slider (removed again in v2.9)
- Aimbot: choice between head and chest removed

### v2.4 – 2026-11-21

- ESP: box of the crocodile smaller and lower

### v2.3 – 2026-11-21

- ESP: box of the satyr taller

### v2.2 – 2026-11-21

- ESP: wider boxes for large enemies
- Box and aim point of the harpy can be moved forward

### v2.1 – 2026-11-21

- ESP: own box size for every enemy type

### v2.0 – 2026-11-21

- Spawning: satyr sniper and another skeleton added, Zeus appears further away, crocodile higher above the ground

### v1.9 – 2026-11-21

- Spawning: gladiators, more skeletons and Hephaestus work; two types that crashed the game removed

### v1.8 – 2026-11-21

- Enemies can be spawned
- Multiplayer maps: all spawn points of the maps can be selected

### v1.7 – 2026-11-21

- Multiplayer maps: you start at a spawn point instead of outside the map

### v1.6 – 2026-11-21

- All text is drawn by the graphics card: no more stutter with many ESP boxes
- Multiplayer maps in the level select
- Fixed: item ESP showed nothing

### v1.5 – 2026-11-21

- Overlay and ESP cost much less performance
- FPS display (removed again in v2.9)
- Line-of-sight check from v1.2 removed because it did not work (new in v2.17)

### v1.4 – 2026-11-21

- Fixed: ESP boxes were in the wrong place after starting a level with the level select
- ESP: box size depends on the enemy type, the type is shown above the box

### v1.3 – 2026-11-21

- Fixed: aimbot mode "while shooting" did nothing
- ESP: items are only shown up to 60 m
- Option to keep the inventory removed from the level select because it was not reliable

### v1.2 – 2026-11-21

- Aimbot with adjustable radius and speed
- ESP boxes for items
- Small HUD that only shows the active functions
- Fixed: ESP boxes were shifted after a normal level change

### v1.1 – 2026-11-21

- ESP: boxes around enemies with health and distance

### v1.0.1 – 2026-11-21

- Fixed: "Waiting for Server" after starting a level with the level select

### v1.0 – 2026-11-21

- Level select starts at the start point of the level
- Option to keep the inventory (removed again in v1.3)

### v0.9 – 2026-11-21

- Level select
- Fixed: A and D were swapped when flying

### v0.8 – 2026-11-21

- Menu with mouse control (F5)
- Fly/noclip
- Freeze enemies, kill all enemies, change skin and suicide in the menu
- Run speed up to 10x, jump height in steps
- Separate functions for giving power-ups and infinite power-ups
- The saved position is deleted when the level changes

### v0.7 – 2026-11-21

- Infinite power-ups, run speed, super jump, FPS limit (removed again in v2.9)
- HUD moved to the bottom right

### v0.6 – 2026-11-20

- Armor, power-ups, gold

### v0.5 – 2026-11-20

- All weapons
- Infinite ammo also refills the magazine
- Fixed: loading the position did not move the player

### v0.4 – 2026-11-20

- Infinite ammo, save and load position
- Health and position are shown

### v0.3 – 2026-11-20

- New keys, because the game uses F1 and F2 for quick save and quick load

### v0.2 – 2026-11-20

- Fixed: the game did not start with the trainer

### v0.1 – 2026-11-20

- First version: overlay and god mode
