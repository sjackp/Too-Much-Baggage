# Too Much Baggage

*Mods that feel like they belong.*

Version 1.9 · [Changelog](CHANGELOG.md)

Preview 19 stash bag appearances under Accessories in the wardrobe.

Jason and Lucia can each save a different choice for every outfit.

## Version 1.8

- Four more finished duffels: 16 red and black, 17 dark brown and tan, 18 black and brown, 19 all black. Styles 01 to 15 and saved choices are unchanged.
- Works next to Glove Compartment: both rows appear under Accessories.
- Changing gloves no longer changes which bag an outfit remembers. Choices saved by 1.7 carry over.

## Version 1.7

Fixes wardrobe detection on saves with an additional stock Accessories category. The extra category remains available.

## Requirements

- GTA VI Xbox build 1.0.2.1, game build 1794606036, running through Vodka.
- ViceHook installed and working. This download does not include ViceHook or Vodka.
- A supported Vodka GameInput build is needed for controller navigation. Keyboard navigation is available without a controller or recognized GameInput build.

## Installation

1. Extract the archive.
2. Copy `StashBag.asi` and the entire `StashBagUI` folder into the same `mods` folder as `ViceHook.dll`.
3. Restart the game.

The mod creates `StashBag.ini` beside the plugin when you save selections. Keep that file when updating if you want to retain your choices. This download does not contain saved settings.

## Choosing a bag

At a wardrobe, open **Accessories**. If Stash Bags is missing, switch to **Footwear** with L1 and back to **Accessories** with R1. Highlight **Watches**, then press Down on the D-pad to reach **Stash Bags**. Press Cross or your controller's equivalent to edit. Use Left and Right to browse the 19 appearances, then press Cross to save or Circle to cancel. Press Up to return to Watches.

The preview uses a temporary bag on the wardrobe character. Existing carried items can prevent a preview from appearing. Selecting **Default** clears the outfit-specific choice and uses the character's fallback style.

In free roam, press **Ctrl+Shift+G** to open the fallback selector. Up and Down choose Jason or Lucia. Left and Right change that character's default. Backspace resets it to the game default and Esc closes the menu.

## How selections work

The mod saves a separate choice for each recognized combination of clothing and accessories. Identical clothing combinations share a choice, even when saved as different outfits. Changing a recognized item can select a different choice. Looks that differ only in unrecognized items can share a choice. Bag and strap pieces are excluded from matching. The mod saves its settings in its INI file and does not modify game saves.

The chosen appearance is supplied to the game as the character's default for newly created bags. The mod reads existing carried bags and does not replace them. The game handles the bag, harness, contents and animations. Different gameplay scenarios should be tested before relying on this behavior everywhere.

The extra wardrobe entry is drawn by ViceHook and disappears while the game is out of focus. It returns when the game regains focus. The entry is in English.

## Uninstallation

Close the game, then remove `StashBag.asi` and the `StashBagUI` folder from the mods folder. Remove `StashBag.ini` as well if you want to delete your saved selections.

## Credits

Uses ViceHook and MinHook. Clothing category information is based on Kerosene. Their license texts are included.

## Building from source

Run `.\Build.ps1 -Tools .\tools` in PowerShell with these paths under `tools`.

- `zig-0.17.1/zig-x86_64-windows-0.17.1/zig.exe`
- `ViceHook-0.3.2/SDK` with `inc` and `lib`
- `minhook-v1.3.3` with `include` and `src`

The plugin and generated UI folder appear under `build`. See [LICENSE](LICENSE) for licensing.

## Keyboard wardrobe controls

With Watches highlighted in Accessories, press Down to reach the added rows. Use Enter to open or save, the arrow keys to browse, and Esc or Backspace to go back. If both wardrobe mods are installed, use the keyboard-enabled builds together.
