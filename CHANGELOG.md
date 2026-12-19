# Changelog

## v1.9.6

Uses the original wardrobe character lookup on Vodka for the Chapter 3 safehouse. Adds a ViceHook keyboard and controller route on LARP City and suppresses stock navigation while the added rows have focus. Keeps the chosen bag after closing the wardrobe and when a hat, shades, mask, headgear, body armor or jacket goes on or off.

## v1.9.5

Fixes a wardrobe compatibility issue where Gloves could refuse to open and Stash Bags could fail to preview or save. The mods now retry with smaller reads if the full wardrobe character pool cannot be read. Thanks to Patu and Wango for testing.

## v1.9.4

Fixes controller navigation after the Vodka update of 18 Dec 2026. Older versions recognised the controller reader in only three exact Vodka builds, so on the new build the controller could not reach the added rows. When the build is not in its list, the mod now finds the reader by its shape, so new Vodka builds work as long as the reader keeps the same layout. It logs `GameInput ready (reader found by scan)` when it does. Keyboard behaviour is unchanged. The same fix ships in Glove Compartment 1.2.2; use both updated together.

## v1.9.3

Fixes keyboard navigation in the wardrobe rows. A key held for about a tenth of a second counted as a second press, so Down from Watches skipped the Stash Bags row, Up skipped back to Watches, and gloves were skipped while cycling. One press now moves one step. The same fix ships in Glove Compartment 1.2.1; use both updated together. Controller behaviour is unchanged.

## v1.9

Adds keyboard navigation to the wardrobe row and lets the row load without a controller or a recognized GameInput build. Supported controller controls remain available.

## v1.8.0

Adds four duffels for a total of 19 appearances. Preserves 1.7 choices and keeps bag selections stable when gloves change.
