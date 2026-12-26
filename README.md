<img src="docs/nasbridge/banner.png" width="100%" alt="SwanStationPS5-NASBridge – silver Disc Swan">

# SwanStationPS5-NASBridge

Play your PS1 disc backups on PS5 directly from a read-only SMB share. Browse covers, filter by region and switch discs without copying your library to the console. Local storage and NFS are also supported.

<p align="center">
  <a href="https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/releases/download/v1.0.1/SwanStationPS5-NASBridge.elf"><img alt="Download standalone ELF installer" src="https://img.shields.io/badge/Download-ELF%20installer-087aca?style=for-the-badge"></a>
  <a href="https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/releases/download/v1.0.1/SwanStationPS5-NASBridge-v1.0.1.zip"><img alt="Download full ZIP with restore tool" src="https://img.shields.io/badge/Download-Full%20ZIP-146056?style=for-the-badge"></a>
</p>

**[v1.0.1 release notes](https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/releases/tag/v1.0.1)** · [SHA256 checksums](https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/releases/download/v1.0.1/SHA256SUMS) · [Installer and rollback](INSTALLER.md) · [SMB guide](NASBRIDGE.md)

Use the **ELF** for a one-file offline installation. The **full ZIP** also includes the restore tool, manual installation package, instructions and license notices.

> [!IMPORTANT]
> NASBridge shares title ID `PPSA98510` with SwanStationPS5. Installing it replaces the existing app. Close the emulator and back up `/data/homebrew/PPSA98510/` and `/data/SwanStationPS5/` before upgrading.

## What you need

- A PS5 homebrew setup with etaHEN, kstuff, ShadowMountPlus and a compatible ELF loader.
- Your own PS1 disc dumps. You can put an optional BIOS dump from your console in `/data/SwanStationPS5/bios/`.
- For network play, a PC or NAS with a readable SMB share on your local network.

## Getting started

Close the app first. If `/data/SwanStation-NASBridge/backup` already exists, move it to safe storage before upgrading. Install v1.0.1 manually to switch to NASBridge updates.

1. Run [SwanStationPS5-NASBridge.elf](https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/releases/download/v1.0.1/SwanStationPS5-NASBridge.elf) once. Wait for the completion notification. If needed, refresh ShadowMountPlus or reboot.
2. Open **SwanStationPS5-NASBridge** and press **Square** on the shelf. Go to **System → SMB shares**.
3. Enter your share address, for example `smb://192.168.1.50/PS1`. Guest access is the default. For a named account, follow the [account setup instructions](NASBRIDGE.md#optional-named-account). Keep passwords out of URLs.
4. Check **Network status**, then return to the shelf and press **L3** to reload. Select a game and press **Cross** to play.

The installer keeps one previous app backup on upgrade. New emulator data folders allow writes by other local users. Use a trusted console and read the [restore instructions](INSTALLER.md#recovery) before rolling back.

## Browsing a large library

![Crash Team Racing selected from 6,620 shelf entries with region filters and RetroAchievements progress](docs/nasbridge/shelf.webp)

*PS5 console test during development. The scan found 7,077 CHD files and grouped 457 extra discs, leaving 6,620 shelf entries.*

- **Scrolling** uses cached filter counts and loads covers near the selected game.
- **Serial numbers** can show as “No serial” until first launch. The emulator remembers detected serials after restart.
- **SMB scan report** under **Settings → System** shows regional totals and how many extra discs were grouped.

## Switching discs

<img src="docs/nasbridge/disc.webp" width="640" alt="Final Fantasy VIII pause menu showing Disc 1 of 4 over SMB">

Keep the same title and region in each filename, for example `Example (USA) (Disc 1).chd` and `Example (USA) (Disc 2).chd`. When the game asks for another disc, hold **R1 + Options** for the configured menu hold time, highlight **Disc**, select the requested number with left or right, then resume.

## Guides and compatibility

[Manual installation](NASBRIDGE.md#manual-installation) · [Controls](REFERENCE.md#controls) · [Settings](REFERENCE.md#settings) · [RetroAchievements](REFERENCE.md#retroachievements) · [Build from source](NASBRIDGE.md#build)

Earlier console tests covered guest SMB, disc swapping, memory cards, save states, RetroAchievements, upgrade and restore. The v1.0.1 shortcut and updater still need console verification.

## Credits and licensing

NASBridge builds on [SwanStationPS5 by darkxex](https://github.com/darkxex/SwanStationPS5) and [SwanStation](https://github.com/libretro/swanstation). The SMB integration uses [libsmb2](https://github.com/sahlberg/libsmb2) and work from [PS5SX2-NASBridge](https://github.com/Finaldarkleaf/PS5SX2-NASBridge).

[Full credits](REFERENCE.md#credits) · [GPL-3.0-or-later](LICENSE) · [Third-party notices](THIRD_PARTY_NOTICES.md) · [Privacy](PRIVACY.md)

No games or BIOS dumps are included. This project is independent of Sony Interactive Entertainment.
