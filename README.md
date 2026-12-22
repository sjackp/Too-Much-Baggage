<div align="center">

# Too Much Baggage

Choose from 19 stash bags in the game’s own wardrobe, and give each of Jason and Lucia’s outfits its own bag.

[**Download**](https://github.com/sjackp/Too-Much-Baggage/releases/latest) · [Install](#install) · [Guide](GUIDE.md) · [Changelog](CHANGELOG.md) · [Report a problem](#report-a-problem) · [Discord](https://discord.gg/H2VmPuv2kh) · [Fluxer](https://fluxer.gg/Z0qk4uIE)

</div>

---

## What you need

- GTA VI Xbox 1.0.2.1 (build `1794606036`) on Windows
- a launcher that loads native `.dll` mods

You don’t need ViceHook or VISE.

## Install

1. In Vodka, turn on **Native mods**, then click **Open folder** next to **Mods folder**.
2. Close the game if it’s running.
3. Unzip the [download](https://github.com/sjackp/Too-Much-Baggage/releases/latest) and copy `StashBag.dll` into that folder.
4. Start the game and load your save.

**Updating from 1.9.7 or older?** Close the game and delete `StashBag.asi` and the `StashBagUI` folder from your mods folder, then copy in `StashBag.dll`. Keep `StashBag.ini`, which holds your saved choices. If you use Glove Compartment, update it to 2.0 at the same time.

## How to use it

Open **Accessories** at any wardrobe and choose **Stash Bags**. Move across the tiles and your character tries on each bag as you go. Press **Wear** to keep one.

A check marks the one you saved. To go back to the character’s usual bag, highlight that tile and press **Remove**.

Each outfit remembers its own bag. Changing gloves won’t affect it, and neither will putting on a hat, shades, a mask, body armor or a jacket, unless you saved a different bag for that exact combination. The guide explains [how outfits are matched](GUIDE.md#how-choices-are-matched).

Your choice applies to new bags. A bag you’re already carrying stays as it is.

## If something is wrong

- **Stash Bags isn’t under Accessories.** Look for `StashBag.log` in your mods folder. No log means the launcher didn’t load the mod, so check that **Native mods** is on. If there is a log, it says what couldn’t start.
- **The row looks like the old version.** Delete `StashBag.asi` from your mods folder and restart the game.
- **The tile color is wrong.** The tile colors are placeholders and don’t match the bags yet. Go by the bag on your character.
- **There’s no preview.** Something you’re carrying can block it. Put carried items away and try again.

More in [known issues](GUIDE.md#known-issues).

## Tested on

I tested the 2.0 release candidate on Vodka 0.8.1 with both wardrobe mods, on their own and alongside ViceHook 0.28.1, VISE 0.9.5 and TrueKeys 0.6.2. I then ran each final file separately. Other launchers and other Vodka versions haven’t been tested with 2.0. If you try one, tell us how it goes.

## Report a problem

Post in **#feedback** on [Discord](https://discord.gg/H2VmPuv2kh) or [Fluxer](https://fluxer.gg/Z0qk4uIE), or open a [GitHub issue](https://github.com/sjackp/Too-Much-Baggage/issues). Tell us what you did and what happened, and attach `StashBag.log` from your mods folder.

If you’ve restarted the game since the problem, attach `StashBag.log.previous` instead.

## Source code

The source isn't public. If you're a modder and want to use something from this mod, ask me on Discord (https://discord.gg/H2VmPuv2kh). I'm usually happy to help if you credit and link the mod.

[Remove the mod](GUIDE.md#saves-and-uninstalling) · [Credits](GUIDE.md#credits) · [License](LICENSE)
