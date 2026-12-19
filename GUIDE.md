# Too Much Baggage guide

[Back to the README](README.md)

## Requirements and tested setups

- GTA VI Xbox 1.0.2.1 (build `1794606036`).
- ViceHook, installed and working. This download doesn't include ViceHook or a runner.

**Keyboard works on every runner that loads ViceHook. On Vodka, the controller works too when the log line below says so.** The row reads the controller through Vodka's own input code, which changes between Vodka releases. Since 1.9.4 the mod finds that code by its shape when your Vodka build isn't one it already knows, so a Vodka update no longer has to break it. To check, open `mods\ViceHook.log` after loading a save:

- `Stash Bag: GameInput ready` or `Stash Bag: GameInput ready (reader found by scan)`: your controller works with the row.
- `Stash Bag: GameInput unavailable; keyboard navigation available`: use the keyboard for the row. Everything else in the wardrobe still works with your controller.

| Runner | ViceHook | Keyboard | Controller | Status | Last checked |
|---|---|---|---|---|---|
| Vodka 18 Dec 2026 update (`6B234131`) | 0.14.2 | ✅ | ✅ | ✅ Tested by author | 2026-12-18 |
| Vodka, earlier builds ² | 0.13.0, 0.14.0, 0.14.2 | ✅ | ✅ | ✅ Tested by author with 1.9.3 | 2026-12-18 |
| Vodka, other builds (including RDNA builds) | 0.3.2 or newer | should work | should work | ⚪ Untested. Send logs if the `GameInput` line says unavailable | – |
| Vodka 0.8.1 (runtime PE timestamp `6B261629`) | 0.19.0 | See test notes | See test notes | Author tested this mod individually | 2026-12-19 |
| CNF Larp Community v1.4-rc.2 (`d659cb9a8f76`) through Americas Launcher ⁴ | 0.19.0 | See test notes | See test notes | Author tested this mod individually | 2026-12-19 |
| VIctory and other larp builds | 0.3.2 or newer | should work | Depends on the runner and ViceHook | Untested with 1.9.6 | – |

² Builds listed in the mod: PE timestamp `6B1B6AAC`, `6B1D04ED` or `6B1DABC2`. Only `6B1DABC2` was tested, with 1.9.3. The log line above is the easy way to check any build.

The author confirmed that the final release build, including the headgear fix, worked on both runners with ViceHook 0.19.0 (release `5a42e27`).

⁴ Controller support needs LARP to read the pad through SDL; the log then shows `LARP SDL pad filter ready` instead of `GameInput ready`. Tested with a DualSense after copying the runner's `bin\sdl\SDL3.dll` to `bin\SDL3.dll`; `play.log` then reports SDL3 input. Without that the runner reads the controller directly and the menu may skip rows. This copy turns off DualSense adaptive triggers and light bar effects.

## Install

1. Extract the archive.
2. Copy `StashBag.asi` and the whole `StashBagUI` folder into the same `mods` folder as `ViceHook.dll`.
3. Restart the game.

To update, replace `StashBag.asi` and `StashBagUI`, and keep `StashBag.ini` to keep your choices.

## How to use it

### Choosing a bag

At a wardrobe, open **Accessories**. Highlight **Watches**, then press Down to reach **Stash Bags**. Select it to edit, browse the 19 appearances with Left and Right, then select to save or press Back to cancel. Press Up to return to Watches.

| In the wardrobe | Keyboard | Xbox controller | PlayStation controller |
|---|---|---|---|
| Move to and from the row | Arrow keys | D-pad ³ | D-pad ³ |
| Edit, then save | Enter | A ³ | Cross ³ |
| Browse appearances | Left / Right arrows | D-pad Left / Right ³ | D-pad Left / Right ³ |
| Cancel | Esc or Backspace | B ³ | Circle ³ |

³ Only when the log shows `GameInput ready` (see above). Otherwise use the keyboard.

The preview uses a temporary bag on the wardrobe character. Existing carried items can stop a preview from appearing. Selecting **Default** clears the outfit's own choice and uses the character's fallback style.

### Fallback style in free roam

Press **Ctrl+Shift+G** to open the fallback selector. Up and Down choose Jason or Lucia. Left and Right change that character's default. Backspace resets it to the game default, and Esc closes the menu. This menu uses the keyboard.

### How choices are matched

The mod saves a separate choice for each recognised combination of clothing and accessories. Identical combinations share a choice, even when saved as different outfits. Changing a recognised item can select a different choice. Looks that differ only in unrecognised items can share a choice. Bag and strap pieces, and gloves since 1.8, are left out of matching, so changing gloves doesn't change the bag an outfit remembers. Since 1.9.6, putting on or taking off a hat, shades, mask, headgear, body armor or jacket keeps the bag too, unless that exact combination has its own saved choice.

The chosen appearance is passed to the game as the character's default for newly created bags. The mod reads existing carried bags and doesn't replace them. The game handles the bag, harness, contents and animations.

Styles 16 to 19 were added in 1.8: 16 red and black, 17 dark brown and tan, 18 black and brown, 19 all black. Styles 01 to 15 are unchanged.

## Known issues

| Symptom | What to do |
|---|---|
| Stash Bags is missing on the first visit | Switch to **Footwear** (L1) and back to **Accessories** (R1) |
| A controller can't reach the row | Check the `GameInput` line in `ViceHook.log`. If it says unavailable, use the keyboard and post the log in #feedback |
| Windows Defender quarantines `ViceHook.dll` (`Trojan:Script/Wacatac.B!ml`) and nothing loads | Seen with ViceHook 0.14.2 on 18 Dec 2026. The flagged file is ViceHook, not this mod, and `!ml` means a machine-learning guess, which hook loaders often trigger. Get ViceHook again from its official release before you decide whether to restore it |
| Keyboard skips a row or saves twice | Use Too Much Baggage 1.9.6 with Glove Compartment 1.2.4. Older pairs move two rows per key press |
| The row disappears when you switch to another window | The row is drawn by ViceHook. It comes back when the game has focus again |
| No preview | Something carried can block the temporary bag. Put carried items away |
| Bag in an unusual situation looks wrong | Only newly created bags use your choice. Not every gameplay situation has been tested |

Saves with an extra stock Accessories category are supported since 1.7. The extra category stays available. The row is in English only.

## Compatibility with other mods

- **Glove Compartment 1.2.4:** use these versions together. Both rows appear under Accessories and share one input hook and one outfit key.
- **Brian's Boatworks & Marina, Home Sweet Home:** author-tested alongside.
- **Wardrobe Studio, Homestead, ExtendedShops:** not tested. Another mod that changes the wardrobe menu may conflict.

## Saves and uninstalling

- Choices are stored in `StashBag.ini` beside the plugin. Game saves aren't modified. The download contains no saved settings.
- To uninstall, close the game, then remove `StashBag.asi` and the `StashBagUI` folder. Remove `StashBag.ini` as well if you want to delete your choices. The wardrobe returns to stock and your save loads as before.
- Keep a copy of `StashBag.ini` before updating if you care about your choices.

## Getting help

See [Report a problem](README.md#report-a-problem) for community links and what to include in a bug report.

## Credits

Uses ViceHook and MinHook. Clothing category information is based on Kerosene. Their license texts are included. See [LICENSE](LICENSE).

## Building from source

Run `.\Build.ps1 -Tools .\tools` in PowerShell with these paths under `tools`:

- `zig-0.17.1/zig-x86_64-windows-0.17.1/zig.exe`
- `ViceHook-0.3.2/SDK` with `inc` and `lib`
- `minhook-v1.3.3` with `include` and `src`

The plugin and generated UI folder appear under `build`.
