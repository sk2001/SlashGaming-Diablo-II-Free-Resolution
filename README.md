# SlashGaming Diablo II Free Resolution (SGD2FreeRes)
This is a project aimed at modding Diablo II to support any resolution.

This is a modified version of [SlashGaming Diablo II Free Resolution](https://github.com/mir-diablo-ii-tools/SlashGaming-Diablo-II-Free-Resolution) by Mir Drualga, changed by sk2001 starting on December 26, 2026. It is reduced to what [D2DX](https://github.com/bolrog/d2dx) needs; see [CHANGELOG.md](CHANGELOG.md) for the changes. Please do not report its problems to the original author.

## Features
- Enables selecting user-specified resolutions from the Video Options menu.
- Automatically adjusts the positions of inventory and UI elements, using 800x600 as a base for positions.
- Allows limited customization of the UI.
- On 1.14D, can leave the game world visible around the inventory, character and stash panels, instead of the stone background (`Transparent Screen Background?`, off by default).
- On 1.14D, can also draw the parts of the map that a screen taller than 600 pixels shows beyond those the game loads (`Load Visible Rooms?`, off by default). Monsters still only appear near the player.

## Compatibility
- Supports 1.09D, 1.13C, 1.13D, and 1.14D. Other versions are left unmodified.
- Supports the Glide video mode through the D2DX wrapper only.

## Usage
The DLL does nothing on its own and is meant to be loaded by D2DX. Singleplayer resolutions and other options are read from the config file. It is `SGD2FreeResolution.json`, unless the DLL has been renamed: `name.dll` then reads `name.json`.

## Multiplayer Use
A transparent screen background shows more of the world than the original game while a panel is open. Keep it off where this is not allowed.

Multiplayer use is restricted to certain gateways. This cannot be changed easily and prevents unintentional abuse where it is not allowed (i.e. Battle.net). If used in unpermitted environments, the resolution is hardcoded to run with only 640x480 or 800x600. It is also still possible to be detected by anti-cheat systems and be banned for unauthorized modification of the game client, even if the functionality is ineffective. Where it is permitted, the resolutions are preset for the server.

Any server owner that wishes to authorize the usage of SGD2FreeRes on their server should contact Mir Drualga on the SlashDiablo Discord.

Servers that permit SGD2FreeRes:
- [Diablo 09](https://www.diablo09.com/): 640x480, 800x600, 856x480, 1068x600
- [SlashDiablo](https://slashdiablo.net/): 640x480, 800x600, 856x480, 1068x600
- [Resurgence](https://resurgence.slashgaming.net/): 640x480, 800x600, 856x480, 1068x600
- [Project Diablo 2](https://www.projectdiablo2.com/): 640x480, 800x600, 856x480, 1068x600
- And more...

## Contribution
SGD2FreeRes is coded in C++20 and compiles as a 32-bit DLL with Visual Studio 2022 and its CMake tools. It uses [a modified SlashGaming Diablo II Modding API](https://github.com/sk2001/SlashGaming-Diablo-II-API) as a submodule.

```
git submodule update --init
cmake -S . -B build -A Win32
cmake --build build --config Release
```

Keep the path of the repository under 110 characters: the longest files of the build would otherwise exceed the Windows limit of 260 characters.

When you submit a pull request, you certify that the code in the pull request is AGPLv3+ compatible. You also certify that you have authorization to submit the pull request with the code changes. You certify that the merging of the pull request with those changes is authorized under the license terms of the AGPLv3+. Finally, you certify that the contribution is licensed under the AGPLv3+.

## Thanks
- [/r/SlashDiablo](https://www.reddit.com/r/slashdiablo/): The community that got me started. The whole reason the project took off.
- [PhrozenKeep](https://d2mods.info/): Community with plenty of information on Diablo II, modding, and resources.
- [bolrog](https://github.com/bolrog): For providing an extended API to enable interfacing with the D2DX Glide wrapper.
- [Jarcho](https://github.com/Jarcho): For adding support for 1.10 and 1.12A.
- Szumigajowy: For supplying the starting point for the tile culling boundary patch.
- Necrolis: All-round code editing genius. Provides good advice.
- [bayaraa](https://github.com/bayaraa): For creating D2GL and directly adding support for it.

## Legal
The project is licensed under the terms of the Affero General Public License, version 3 or higher, with exceptions. Components may be licensed under other terms, so check LICENSE for more details. If you wish to apply for a proprietary license exception, please contact Mir Drualga on the SlashDiablo Discord channel.

Diablo II and Diablo II: Lord of Destruction are registered trademarks of Blizzard Entertainment. This project is not affiliated with Blizzard Entertainment in any way.
