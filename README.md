![Will Rock Trainer](screenshots/banner.jpg)

# Will Rock Trainer

In-game trainer for **Will Rock** (2003, PC): god mode, weapons, movement, ESP, radar, aimbot, spawning, arena waves, level select and profiles, all in a menu you open with **F5**. It is a single `ddraw.dll` next to the game's EXE; no game files are changed.

> **Not for speedruns.** The overlay shows "NOT FOR RUNS" on purpose. The trainer is meant for practice and for fun in single player, not for runs and not for online games.

## Contents

- [Screenshots](#screenshots) · [Installation](#installation) · [Usage](#usage) · [Functions](#functions) · [Keys](#keys)
- [Files](#files) · [Compatibility](#compatibility) · [Build](#build) · [Changelog](#changelog) · [License](#license)

## Screenshots

**Spawned boss, ESP and small HUD (top right)**

![Spawned Zeus with ESP box and the small HUD of the trainer](screenshots/willrock_trainer_boss.jpg)

**ESP: name, health and distance; the circle is the aimbot radius**

<p>
<img src="screenshots/willrock_trainer_esp.jpg" width="49%" alt="ESP boxes around two cyclopes">
<img src="screenshots/willrock_trainer_esp_group.jpg" width="49%" alt="ESP boxes around a group of satyrs">
</p>

**Radar and arrow to the nearest enemy**

<p>
<img src="screenshots/willrock_trainer_arrow.jpg" width="49%" alt="Red arrow with the distance to the nearest enemy">
<img src="screenshots/willrock_trainer_radar.jpg" width="49%" alt="Radar with enemies in front of the player">
</p>

<img src="screenshots/willrock_trainer_radar_hud.png" width="260" alt="Small HUD with the radar below">

**Menu (F5)**

<p>
<img src="screenshots/willrock_trainer_menu_player.png" width="49%" alt="Menu: Player">
<img src="screenshots/willrock_trainer_menu_movement.png" width="49%" alt="Menu: Movement">
<img src="screenshots/willrock_trainer_menu_combat.png" width="49%" alt="Menu: Combat and aimbot">
<img src="screenshots/willrock_trainer_menu_esp.png" width="49%" alt="Menu: ESP">
<img src="screenshots/willrock_trainer_menu_spawning.png" width="49%" alt="Menu: Spawning">
<img src="screenshots/willrock_trainer_menu_levels.png" width="49%" alt="Menu: Levels">
<img src="screenshots/willrock_trainer_menu_profiles.png" width="49%" alt="Menu: Profiles">
<img src="screenshots/willrock_trainer_menu_settings.png" width="49%" alt="Menu: Settings">
</p>

These pictures show v2.23; the functions added in v2.25 are not in them yet.

**Small HUD (F3)**

![Small HUD with the active functions](screenshots/willrock_trainer_small_hud.png)

## Installation

1. Download the ZIP from the [latest release](../../releases/latest).
2. Extract `ddraw.dll` into the game's `bin` folder, next to `WillRock.exe`. If there already is a `ddraw.dll`, make a backup of it first.
3. Start the game and press **F5**.

The trainer starts in German. To switch: F5 > **Einstellungen** > **Sprache / Language**. The choice is saved.

**Uninstall:** delete `bin\ddraw.dll` and the folder `bin\wrtrainer\`.

## Usage

- **F5** opens and closes the menu. The categories are on the left, their functions on the right with value and key.
- **Mouse:** left click = switch, run or drag a slider; right click = back, or one step down on sliders and selections.
- **Keyboard:** arrows = row and value, Enter = run, Page Up / Page Down = category, Backspace = back, Esc = close.
- **Settings** has the menu size (automatic or 80–200 %) and the position of the small HUD.

## Functions

| Category | Functions |
| --- | --- |
| Player | God mode, infinite ammo, infinite power-ups; give all weapons, armor, power-ups, gold; change skin, suicide |
| Movement | Run speed, jump height, game speed 0.1x–3x, fly/noclip, teleport to the crosshair, save/load position (9 per level, kept after a restart) |
| Combat & aimbot | Damage to enemies x1–x10, freeze enemies, kill all enemies, change the difficulty while playing; aimbot with radius and speed, only takes visible targets |
| ESP | Boxes around enemies and items with adjustable range, dead enemies, box editor; secrets, radar, arrow to the nearest enemy, enemy counter and level statistics in the small HUD |
| Spawning | Normal enemies, large enemies and bosses, health, armor, gold, weapons, ammo, power-ups; arena waves |
| Levels | All chapters and the multiplayer maps |
| Profiles | Save settings, load them automatically in a level or at game start |
| Settings | Language, menu size, small HUD (6 positions), keys |

- **Radar:** enemies red, items yellow, secrets light blue; a triangle means higher or lower than you. Range, size and corner can be changed.
- **Level statistics:** time, run speed, kills, secrets and gold.
- **Arena waves:** growing waves of enemies appear around you, with supplies in between. Single player only. An enemy that cannot reach you keeps the wave open; Alt+6 kills it.
- **Difficulty:** single player only and not saved. The number of enemies changes from the next level on.

The trainer also fixes a crash of the game: the load menu no longer crashes on a savegame that has no preview picture.

## Keys

All keys can be changed in the menu: **Settings** > **Change keys**. Click a function and press the new key (also with Shift or Ctrl); right click removes the key. The wheel click and the side buttons of the mouse work too, the left and right button and scrolling do not. An orange "!" means that the game or the graphics mod already uses it.

| Default key | Function |
| --- | --- |
| F5 | Menu |
| F3 | Small HUD on/off |
| F4 | Write a memory dump (for bug reports) |
| F7 | Teleport to the crosshair |
| F8 | Game speed on/off |
| F11 / Shift+F11 | Spawn the last enemy / item again |
| Num 1 | God mode |
| Num 2 | Infinite ammo |
| Num 3 | All weapons |
| Num 4 | Armor 100 |
| Num 5 | Give power-ups |
| Num 6 | Infinite power-ups |
| Num * | +500 gold |
| Num 8 | Run speed |
| Num 0 | Jump height |
| Num - | Fly/noclip (WASD, Space up, C down, Shift fast) |
| Num 7 / Num 9 | Save / load position (in the chosen slot) |
| Num + | ESP: enemy boxes |
| Num . | Aimbot |

The functions added in v2.25 have no default key; you can give them one in **Change keys**: position slot, radar, arrow, enemy counter, statistics, secrets, waves, difficulty.

The game's own debug keys, also listed in the menu: Alt+1 freeze enemies, Alt+5 change skin, Alt+6 kill all enemies, Alt+8 suicide.

## Files

The trainer creates the folder `bin\wrtrainer\`:

| File | Content |
| --- | --- |
| `wrt_settings.cfg` | Language, menu size, HUD position, radar, waves |
| `wrt_positions.cfg` | Saved positions |
| `wrt_keys.cfg` | Own keys (delete the file = default keys) |
| `wrt_profiles.cfg` | Profiles |
| `wrt_boxes.cfg` | ESP box sizes |
| `wrt_log.txt` | Log (in German); please attach it to bug reports |

## Compatibility

The trainer uses fixed memory addresses, so it only works with the EXE it was made for:

- `WillRock.exe`, 2,584,576 bytes
- SHA-256 `7ef350b294ec0ac87cbcf04b193f1a96e6c598baeff62ec572cb1b5b13cd31b7`

It works together with the [Will Rock graphics mod](https://github.com/o0ro/willrock-o0ro-GFX) (`dsound.dll`). The trainer hides itself while the photo mode of the graphics mod runs.

## Build

Needs [LLVM for Windows](https://github.com/llvm/llvm-project/releases) and Git Bash. No Windows SDK, no C runtime.

```sh
sh build.sh
```

Output: `build/ddraw.dll`.

## Changelog

See [CHANGELOG.md](CHANGELOG.md).

## License

© 2026 [**o0ro**](https://github.com/o0ro) – [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)

- You may share and modify this work **with credit to [o0ro](https://github.com/o0ro)** and a link to this repository.
- **No commercial use.**
- Modified versions must use the same license.

"Will Rock" and all game files belong to their respective owners. This repository contains no original game files.
