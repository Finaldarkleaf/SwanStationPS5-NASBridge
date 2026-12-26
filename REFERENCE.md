# SwanStationPS5-NASBridge reference

[Back to the NASBridge overview](README.md) · [Installation and rollback](INSTALLER.md) · [SMB setup](NASBRIDGE.md)

Adapted from the original SwanStationPS5 documentation. Some optional tools and features described here are separate from the NASBridge release. For NASBridge builds, follow the [build guide](NASBRIDGE.md#build).

### Folders on the console

```text
/data/homebrew/PPSA98510/     the app
/data/SwanStationPS5/
├── games/<Game name>/        your games, one folder per game (a cheats.cht here overrides the library)
├── bios/                     optional: your BIOS dump (scph*.bin)
├── covers/                   your own cover images (named like the game, or picked on the shelf);
│                             downloads in default/ and 3d/, picks in custom/
├── cheats/                   the .cht library
├── saves/                    memory cards, one per game
├── states/                   save states, 10 slots per game
├── logs/SwanStationPS5.log            the session log (send this with bug reports)
├── retroachievements.ini     RetroAchievements sign-in (token only)
└── SwanStationPS5.ini                 settings
```

## Covers for games without one

Covers are downloaded by the game's serial. A game that is not found (a homebrew, a translation, a hack) shows a plain title card until you give it a cover.

### Copy the image yourself (FTP, USB or the PC tool)

Name the image like the game's disc file, without the extension. For `yume_nikki.cue`, the cover is `yume_nikki.png`, and it goes in one of these places:

| Where | File name |
|---|---|
| The game's own folder, next to the `.cue` | `yume_nikki.png`, or just `cover.png` |
| `/data/SwanStationPS5/covers/` | `yume_nikki.png`, the game's title (`Yume Nikki.png`) or its serial (`SLPS-01234.png`) |

```text
/data/SwanStationPS5/games/Yume Nikki/
├── yume_nikki.cue
├── yume_nikki.bin
└── yume_nikki.png        ← the cover
```

SwanStationPS5 looks for covers in this order and uses the first it finds:

1. `cover` or the disc file's name in the game's folder.
2. The game's title, the disc file's name or the serial in `covers/`.
3. Covers already downloaded (`covers/default/`, `covers/3d/`), then a download by serial.

### Good to know

- Formats: `.png`, `.jpg` and `.jpeg`, with the extension in lowercase. Other formats (`.webp`, `.bmp`, `.gif`) are not read.
- Large images are scaled down to 640 px tall, so there is no need for more.
- If the new cover does not show up, restart SwanStationPS5 so it scans the library again.

## Controls

**On the shelf**

| Button | Does |
|---|---|
| D-pad or left stick | Browse the games |
| L1 / R1 | Category (All games, Recently played, Favorites...) |
| Cross | Play |
| Triangle | Game details (hold Triangle there to delete the game's files) |
| Square | Settings |
| R3 | Favorite |
| Touchpad | Memory cards |
| OPTIONS | Sort order |
| Circle | Back |

**In a game**

| Button | Does |
|---|---|
| OPTIONS | PS1 START |
| Touchpad tap | PS1 SELECT |
| Hold R1 + Options for the configured duration | The SwanStationPS5 menu (*Settings → Controls → Game menu combination* can change it to touchpad + R3, or OPTIONS + touchpad) |
| Hold the touchpad + R2 | Fast forward |
| Hold the touchpad + L2 | Rewind (turn on *Settings → System → Rewind*) |
| Hold the touchpad + Square | Screenshot (in `/data/SwanStationPS5/screenshots`) |
| Hold the touchpad + Triangle / Circle | Start or pause / reset the speedrun timer |
| R3 (light gun games) | Re-centre the aim |
| Left stick | Analog stick; on digital-only games it also drives the D-pad (*Left stick as D-pad* in Settings) |

The **SwanStationPS5 menu** has:
- resume
- save and load state (slots 0–9), and the auto-saves
- disc change, for multi-disc games
- cheats, and *Find a code* to make your own
- achievements
- the manual and text guides, when the game has them
- settings
- reset
- quit to the shelf

It also shows the time and how long you've been playing.

**Text guides:** put a walkthrough or FAQ (`.txt`) in the game's folder, or in a `guides` folder inside it, and read it from the SwanStationPS5 menu → Guide. **Manuals:** page images (`1.jpg`, `2.jpg`...) in `<game folder>/manual/`.

## Settings

| Section | Settings |
|---|---|
| Display | Aspect ratio, texture filtering (including MMPX), shader (LCD3x, CRT Royale and Royale Fast, Newpixie, Hyllian NTSC, Mattias, Lottes, Pi, zfast LCD, NTSC), crop black edges, integer scaling, smooth final scaling, scanlines, border, game artwork border, brightness, colours, FPS counter, load HD textures, double frames, and SwanStation's display options |
| Graphics | Internal resolution (native to 16x), PGXP, true colour, supersampling, the renderer's own *Legacy* options (accurate blending, close gaps between polygons, exact lines, HD texture blocks), and SwanStation's enhancement options (MSAA, PGXP details...) |
| Controls | Controller (digital or DualShock), left stick as D-pad, vibration, light bar, players (multitap), player order, dead zone, stick response, rumble feel, trigger effects, gas and brake on R2 / L2, light gun, button mapping, and SwanStation's controller port options |
| Achievements | Account, your profile, unlock pop-ups and their style, progress tracker, challenge indicators, leaderboard tracker, hardcore mode |
| Library | Theme, cover style, download missing covers, sort, your library, memory cards, rescan |
| System | SwanStationPS5 (start the BIOS, games folder on USB drives, NFS shares), region, PS1 startup intro, fast CD loading, known game fixes, SwanStation's console and advanced options, quick resume, rewind, auto-save, who's playing (profiles), settings from your phone, language, unlocking `/data`, PS5SX2 Helper whitelist |

Hold **Triangle** for a second in Settings to put the selected tab's settings back to their defaults. Video settings apply while you play. Internal resolution, PGXP, region, BIOS, controller and SwanStation's options apply from the next game.

For GPU-readback stutters with the Vulkan renderer, enable **Graphics → Use Software Renderer For Readbacks (Restart)** and restart the game. This is off by default; its setting is `swanstation_GPU_UseSoftwareRendererForReadbacks=true` in the active global or per-game INI.

## RetroAchievements

SwanStationPS5 never asks for your password on the console. You sign in once from your PC: the tool swaps your password for a login token, and only the token is copied to the PS5.

```bash
python tools/SwanStationPS5_sync.py ra-login --host <PS5 IP>
```

Restart SwanStationPS5 and it signs in by itself. Start a game, and if it has an achievement set, a banner shows how many you have unlocked.

With several profiles (Settings → System → Who's playing), each person signs in for their own profile, using its name as shown on the console:

```bash
python tools/SwanStationPS5_sync.py ra-login --host <PS5 IP> --profile "Player 2"
```

- **Challenge indicators** (Settings → Achievements, on by default): while a challenge achievement's condition is being met, its badge shows bottom left in game and the achievements list marks it *Challenge*. It goes away when the challenge fails or the achievement unlocks, and on reset, closing the game or loading a state.
- **Leaderboards**: with hardcore mode on, the live timer or value of an attempt shows top left (Settings → Achievements → Leaderboard tracker), and when it is submitted a notice gives your rank and best score.
- **Discs in .chd** are hashed like the uncompressed disc image, so the same Redump sets load whether the game is a .bin/.cue, an .iso or a .chd.
- **Your profile** (Settings → Achievements) shows your points, the games you've mastered, recent unlocks and the games closest to mastery. Covers show a trophy badge with your progress.

- **Hardcore mode** (Settings → Achievements) turns off loading states and cheats, as RetroAchievements requires. Turning it on restarts the running game.
- Hardcore mode follows RetroAchievements' [hardcore compliance requirements](https://docs.retroachievements.org/general/hardcore-compliance-requirements.html): cheats, save states, quick resume, rewind and autosave are off; turning it on resets the running game; fast-forward is off; there is no slow motion or frame advance. The user agent sent to the server is `SwanStationPS5/<version> (PS5) rcheevos/<version>`.
- Without a connection, unlocks are kept and sent when the console is back online.
- Games are recognised by the same disc hash RetroArch uses, so the usual RetroAchievements-compatible dumps (Redump) work. When a version isn't in any set (some PlayStation Store or patched images), SwanStationPS5 says so.

## Cheats

Nothing to install: when a game starts, SwanStationPS5 finds its file among libretro-database's PlayStation cheats and downloads it (the first time, the list appears a few seconds into the game). Games without a file there have no cheats.

In a game, open the SwanStationPS5 menu → **Cheats** and switch codes on and off. Cheats tied to one level ("... Stage") can freeze the game when the level ends: turn them off before. Your choice is remembered per game. To use your own codes, put a `cheats.cht` in the game's folder.

## PC tool

`tools/SwanStationPS5_sync.py` runs on Windows with Python 3 (and [7-Zip](https://www.7-zip.org/) for archives).

```bash
python tools/SwanStationPS5_sync.py plan    --source "D:\Games\PS1"                 # what it would do, read-only
python tools/SwanStationPS5_sync.py sync    --source "D:\Games\PS1" --host <PS5 IP>  # prepare + upload, one game at a time
python tools/SwanStationPS5_sync.py covers  --host <PS5 IP>                     # covers for your games
python tools/SwanStationPS5_sync.py cheats  --host <PS5 IP>                     # the cheat library
python tools/SwanStationPS5_sync.py bios    scph5501.bin --host <PS5 IP>        # your own BIOS dump
python tools/SwanStationPS5_sync.py ra-login --host <PS5 IP>                    # RetroAchievements
python tools/SwanStationPS5_sync.py app     --app-dir PPSA98510 --host <PS5 IP> # install or update the app
```

`sync` handles the whole library, one game at a time:
- unpacks `.7z` / `.rar` / `.zip` archives, including archives inside archives and split archives
- writes missing `.cue` sheets and `.m3u` playlists for multi-disc games
- skips duplicates
- uploads to `/data/SwanStationPS5/games/`
- sets the permissions

It remembers what is already on the console, so you can run it again whenever you add games.

## Known limitations

- **SwanStation works best with a BIOS** for the game's region; without one it uses its built-in OpenBIOS, which is less compatible.
- **Sandboxed mode.** If etaHEN won't unlock `/data`, SwanStationPS5 still runs: it reads the game list the PC tool uploads (`library.txt`) instead of listing the folder.
- **Closing from the PS button** crashed the console once during testing while `/data` was unlocked through etaHEN. If it happens to you, set *Settings → System → Unlock /data with etaHEN* to Off and let us know.
- The PS5's own keyboard and on-screen keyboard aren't used, so text entry (like the RetroAchievements sign-in) happens on the PC.

## Credits

SwanStationPS5 is built on the work of a lot of people. Thank you all.

* **SynoPiia**, for [PSXS5](https://github.com/SynoPiia/PSXS5), part of whose code this project builds on.

* **The SwanStation and DuckStation contributors**, for [SwanStation](https://github.com/libretro/swanstation), the emulator SwanStationPS5 runs.
* **Mihawk-99**, for the PS5 port of Mesa's RADV Vulkan driver ([PS5_Mesa](https://github.com/mihawk-99/PS5_Mesa), [PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan)) and the payload SDK it is built with ([PS5_PayloadSDK](https://github.com/mihawk-99/PS5_PayloadSDK)), **Crux2**, for the RADV patches that driver carries, and **the Mesa contributors**, for the driver itself.
* **Press5elect and Crux2**, for [PSSwanStation](https://github.com/Press5elect/PSSwanStation) (GPL-3.0-or-later): the hardware renderer of the emulator core SwanStationPS5 runs is theirs, with its accurate blending, its closing of the gaps between polygons, its exact lines and its HD texture blocks. Using it fixed the corrupt textures the stock renderer drew on the PS5, and SwanStationPS5's own renderer features (the sprite texture filter, MMPX, line detection, true colour and PGXP fixes) are carried on top of it.
* **BlackBearReloaded**, for [ps5-native-app-boilerplate](https://github.com/blackbearreloaded/ps5-native-app-boilerplate), the build pipeline, runtime and deploy tooling that turn SwanStationPS5 into a home-screen app.
* **John Törnblom**, for the [ps5-payload-dev](https://github.com/ps5-payload-dev) SDK, and PacBrew's SDL2 and libcurl ports.
* **SvenGDK**, for [SharpProspero](https://github.com/SvenGDK/SharpProspero), whose ELF converter and FSELF writer sign `eboot.bin`.
* **The etaHEN team**, for [etaHEN](https://github.com/etaHEN/etaHEN): the HEN, its FTP server and ELF loader, and the on-demand jailbreak SwanStationPS5 asks for to reach `/data`. Thanks also to the kstuff authors and maintainers.
* **drakmor**, for [ShadowMountPlus](https://github.com/drakmor/ShadowMountPlus), which puts SwanStationPS5 on the home screen, and **VoidWhisper**, for ShadowMount, which it's based on.
* **ArkSama / Team PHU and mpereiraesaa**, for [PS5-Lapy-JB-Daemon](https://github.com/ArkSama/PS5-Lapy-JB-Daemon), the fallback sandbox elevation.
* **[RetroAchievements](https://retroachievements.org)**, for the achievements, the community that makes the sets, and its [rcheevos](https://github.com/RetroAchievements/rcheevos) library.
* **[xlenore/psx-covers](https://github.com/xlenore/psx-covers)**, for the covers the shelf downloads.
* **sodaraptor** ([@sodaraptor_dev](https://sodaraptor.itch.io/psx-jewel-case)), for the PSX jewel case model and textures the shelf's 3D cases are built from: [Hypnagogia 無限の夢 Boundless Dreams Jewel Case](https://sketchfab.com/3d-models/hypnagogia-boundless-dreams-jewel-case-20e4780167b6441fb364060c79870378) (CC-BY 4.0), with each game's own cover in place of its art.
* **The [libretro-database](https://github.com/libretro/libretro-database) contributors**, for the PlayStation cheat library.
* **Swordpdf**, for [PS5SX2](https://github.com/Swordpdf/PS5SX2). Its shelf and project page inspired SwanStationPS5's, and studying it and the other PS5 emulator ports showed how a native emulator title runs on the console.
* **Ronnie Sahlberg**, for [libnfs](https://github.com/sahlberg/libnfs) (LGPL-2.1-or-later), the NFS client behind *Games on an NFS server*, and **tutifrutas**, for the [SwanStationPS5 fork](https://github.com/tutifrutas/SwanStationPS5) whose console configuration of it is used here.
* **Swordpdf and AMD**, for the frame interpolation behind *Generate frames*: [PS5SX2](https://github.com/Swordpdf/PS5SX2)'s port of AMD FSR 3 (FidelityFX SDK), as first integrated in PSXS5 by SynoPiia.
* **Al-Azif**, for [ps-disc-detect](https://github.com/Al-Azif/ps-disc-detect) (GPL-3.0): the disc installation follows its way of reaching the drive through the CAM pass-through and of dumping a CD to `.bin` and `.cue` with `READ CD`. And **Swordpdf**, for [PS5SX2](https://github.com/Swordpdf/PS5SX2)'s disc code and its rule that a command only counts as done when the drive handed over every byte.
* **crashGG** ([github.com/crashGG](https://github.com/crashGG)), for MMPX 3.0 and MMPX 3.2, the texture filters of the same names, and **Morgan McGuire and Mara Gagiu**, for [MMPX](https://casual-effects.com/research/McGuire2021PixelArt/), the pixel art filter they are built on (MMPX Basic).
* **Hans-Kristian Arntzen (Themaister)**, for the NTSC shaders, **TroggleMonkey and Hyllian** for CRT Royale and CRT Royale Fast, **Hyllian** for CRT Hyllian NTSC, **Mattias Gustavsson** and **hunterk** for CRT Newpixie, **Mattias** for CRT Mattias, **Timothy Lottes**, **davej** and **Greg Hogan** for the CRT Lottes, CRT Pi and zfast LCD shaders, and **Gigaherz** for LCD3x.
* **Sam Lantinga and the SDL contributors** for [SDL2](https://www.libsdl.org/), **Daniel Stenberg** for [curl](https://curl.se/), **Sean Barrett** for [stb](https://github.com/nothings/stb), **Rasmus Andersson** for the [Inter](https://github.com/rsms/inter) font, **Google and Adobe** for [Noto Sans JP](https://github.com/notofonts/noto-cjk) (the Japanese text, and the Japanese titles of memory card saves), and **Doug Lea** for [dlmalloc](https://gee.cs.oswego.edu/dl/html/malloc.html).
* **Microsoft's [DirectXTex](https://github.com/microsoft/DirectXTex)**, **[Pillow](https://python-pillow.org/)** and **[7-Zip](https://www.7-zip.org/)**, for the art pipeline and the PC tool.
* Developed with the help of [Claude Code](https://claude.com/claude-code).

Licences for everything above are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Legal

[Privacy policy](PRIVACY.md) · [Third-party notices and shipped cores](THIRD_PARTY_NOTICES.md)

SwanStationPS5 is free software under the GPL-3.0-or-later. SwanStation is GPL-3.0.

SwanStationPS5 is not affiliated with or endorsed by Sony Interactive Entertainment. "PlayStation" is a registered trademark of Sony Interactive Entertainment Inc. It is used here only to describe what the emulator does.

SwanStationPS5 doesn't include and won't provide BIOS files, games or keys. Only use dumps of discs and consoles you own.
