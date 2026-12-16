# JADE for Pokopia

Jade is the information HUD mod for Pokémon Pokopia on Recompia. It was inspired by Snownee's Jade mod for Minecraft. [Minecraft Jade](https://modrinth.com/mod/jade)

Point the camera at a nearby block, or point at it directly in the game's mouse mode. The tooltip shows the block's name in the game's language. Enable **Show unnamed targets by ID** in the Mods settings to inspect scenery with no recognized name.

JADE was previously called Block Lens. The package still uses the `block_lens` mod ID so existing settings carry over.

Camera aim looks through seawater to the block behind it. Mouse mode hides the tooltip when the game reports seawater as the pointer hit.

- **F7** shows the target's terrain or object ID and tile coordinates while held.
- **F8** toggles the tooltip for this session.
- The Mods settings let you change both keys and hide item icons. On Windows, you can also pick the tooltip position. Key changes take effect after restarting.
- Item icons use the local PokoHex export in `pokohex_data/images/items`. The tooltip shows the name by itself when the corresponding image is unavailable.
- Move hints cover common terrain, tall grass, dry crops, and ripe crops. Recognized crops show sprout, growing, or ready to harvest. The bar tracks these visible growth stages.

Block damage and breaking progress are not available in this release.

## Play

JADE supports Pokémon Pokopia 3.0.0 with Recompia 0.25.5 and the 2.0.1a build. Use borderless or windowed mode on Windows x64. Linux x64 and ARM64 use Recompia's in-game notification area for the tooltip and show crop growth as text.

1. Close the game and download the `.pkmod` from the [latest GitHub release](https://github.com/imhlq/pokopia-block-lens/releases/latest).
2. Put it in Recompia's `mods` folder. If you're updating, remove the previous `block_lens-*.pkmod` first.
3. Start the game from the Recompia launcher and allow the code mod if prompted.

## Build

From the source folder, run this with Python 3.11 or newer.

```powershell
python build.py --game-dir "C:\path\to\Recompia"
```

The script builds a package for your platform in `build/`. It uses Recompia's bundled Zig on Windows or Zig on your PATH on Linux. To build a single package for Windows and both Linux architectures, use `--all-platforms --zig PATH` with a full Zig distribution. If the source is in `mod_sources/block_lens` under your Recompia installation, omit `--game-dir`.

To verify the numeric name indexes against a local dump, run `python build_names.py --game 3.0.0 --check --romfs "C:\path\to\RomFS"`. Pass `--game 2.0.1` for that version. The build uses the checked-in indexes and doesn't need the game dump.

## License

JADE for Pokopia and the bundled Modtopia SDK are MIT-licensed. The SDK header is pinned to [Recompia v0.13.9](https://github.com/Dittobyte/Recompia/tree/8e79edb2f3649348ac095295ee2375000188d4e7/runtime/third_party/modtopia).
