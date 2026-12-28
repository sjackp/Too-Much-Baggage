<div align="center">

# Too Much Baggage

Choose from 19 stash bags in the game’s own wardrobe, and give each of Jason and Lucia’s outfits its own bag.

[**Download**](https://github.com/sjackp/Too-Much-Baggage/releases/latest) · [Install](#install) · [Guide](GUIDE.md) · [Changelog](CHANGELOG.md) · [Report a problem](#report-a-problem) · [Discord](https://discord.gg/uFNfZY4MCX) · [Fluxer](https://fluxer.gg/YsZkVK3l)

On Linux with PengVIn? Get the PengVIn build from the [Releases page](https://github.com/sjackp/glove-compartment/releases/tag/pengvin-v2.1.2).

</div>

<!-- photos -->
![Jason trying on the Floral stash bag at the wardrobe](images/cover.jpg)
<!-- /photos -->

---

## What you need

- GTA VI Xbox 1.0.2.1 (build `1794606036`) on Windows
- a launcher that loads native `.dll` mods

You don’t need ViceHook or VISE.

## Install

1. Open your mods folder:
   - **Vodka:** turn on **Native mods**, then click **Open folder** next to **Mods folder**.
   - **larp-more-better and LarpCity:** open the `mods` folder next to the `bin` folder.
2. Close the game if it’s running.
3. Unzip the [download](https://github.com/sjackp/Too-Much-Baggage/releases/latest) and copy `StashBag.dll` into that folder.
4. Start the game and load your save.

Using ViceHook or VISE? The steps are the same. `StashBag.dll` still goes in your mods folder, and there are no icons or other files to copy.

**Updating from 2.0 or newer?** Close the game and replace `StashBag.dll`. Your saved choices stay.

**Updating from 1.9.7 or older?** Close the game and delete `StashBag.asi` and the `StashBagUI` folder from your mods folder, then copy in `StashBag.dll`. Keep `StashBag.ini`, which holds your saved choices. If you use Glove Compartment, update it to 2.1.2 at the same time.

## How to use it

Open **Accessories** at any wardrobe and choose **Stash Bags**. Move across the tiles and your character tries on each bag as you go. Press **Wear** to keep one.

<!-- photos -->
| Open Stash Bags | Try them on |
| --- | --- |
| ![Stash Bags in the Accessories menu](images/menu.jpg) | ![Lucia wearing the Black & Gray bag](images/lucia-black-gray.jpg) |
<!-- /photos -->

A check marks the one you saved. To go back to the character’s usual bag, highlight that tile and press **Remove**.

Each outfit remembers its own bag. Changing gloves won’t affect it, and neither will putting on a hat, shades, a mask, body armor or a jacket, unless you saved a different bag for that exact combination. The guide explains [how outfits are matched](GUIDE.md#how-choices-are-matched).

Your choice applies to new bags. A bag you’re already carrying stays as it is.

## If something is wrong

- **Stash Bags isn’t under Accessories.** Look for `StashBag.log` in your mods folder. No log means the launcher didn’t load the mod, so check that **Native mods** is on. If there is a log, it says what couldn’t start.
- **The row looks like the old version.** Delete `StashBag.asi` from your mods folder and restart the game.
- **There’s no preview.** Something you’re carrying can block it. Put carried items away and try again.

More in [known issues](GUIDE.md#known-issues).

## Tested on

I tested 2.0.3 with Leonida Outfitters 2.1.0: its Wardrobe Studio version on Vodka 0.9.0 and its Immersive version on larp-more-better 0.8.1. The Immersive + Pause Menu version of Leonida Outfitters hasn’t been tested.

I tested 2.0.2 on Vodka 0.9.0, larp-more-better 0.8.1 and LarpCity v1.4-rc.2, together with Glove Compartment and Brian’s Boatworks & Marina, and with ViceHook and VISE installed. Other launchers haven’t been tested. If you try one, tell us how it goes.

## Report a problem

Post in **#feedback** on [Discord](https://discord.gg/uFNfZY4MCX) or [Fluxer](https://fluxer.gg/YsZkVK3l), or open a [GitHub issue](https://github.com/sjackp/Too-Much-Baggage/issues). Tell us what you did and what happened, and attach `StashBag.log` from your mods folder.

If you’ve restarted the game since the problem, attach `StashBag.log.previous` instead.

## Source code

The source isn't public. If you're a modder and want to use something from this mod, ask me on Discord (https://discord.gg/uFNfZY4MCX). I'm usually happy to help if you credit and link the mod.

[Remove the mod](GUIDE.md#saves-and-uninstalling) · [Credits](GUIDE.md#credits) · [License](LICENSE)
