# SwanStationPS5-NASBridge v1.0.0

For automatic installation and rollback, follow the [ELF guide](INSTALLER.md).

## Manual installation

This build shares **PPSA98510** with SwanStationPS5. Installing it replaces the existing app. Back up the app, saves, memory cards and settings first. Keep the previous package for rollback.

1. Download the full ZIP from [Releases](../../releases/tag/v1.0.0). Extract the bundle, then extract `PPSA98510.zip`.
2. Close the emulator. On a PS5 already set up for SwanStationPS5, copy the extracted folder to `/data/homebrew/`. Check that the executable is at `/data/homebrew/PPSA98510/eboot.bin`. Keep the existing data folders intact. For first-time setup see [requirements](README.md#what-you-need) and [installation](README.md#getting-started).
3. Restart ShadowMountPlus or reboot. Look for **SwanStationPS5-NASBridge** on the dashboard and **v1.0.0** on the shelf. The Actions workflow packages the Disc Swan icon and converts the approved artwork to two 3840 × 2160 BC7 textures for the dashboard and launch screen. The PS5 package version is **01.006.010**.
4. To roll back, close the emulator and restore the previous app folder from backup.

## Connect an SMB share

Open **Settings → System → SMB shares**. Existing guest addresses carry over. Enter an IPv4 address such as `smb://192.168.1.50/PS1` and use semicolons between shares. NFS addresses have their own entry. **Network status** shows the last mount result. Restart after changing account details.

For example, a share named `PS1` can contain all three of these files:

- `1Xtreme (USA).chd`
- `psx (europe)/Example (Europe).chd`
- `psx (japan)/Example (Japan).chd`

Use **L3** on the shelf to reload. Under **Settings → System**, open **SMB scan report** for regional counts and grouped discs. The shelf counts a multi-disc set once. Keep the same base name and region for each disc, for example `Example (USA) (Disc 1).chd` and `Example (USA) (Disc 2).chd`. At a game's disc prompt, open the pause menu, change **Disc** with left or right and resume. Keep related CUE and BIN files together.

### Optional named account

For an existing guest setup, leave this file absent. Otherwise create `/data/swanstation-smb.ini` locally on the console using a dedicated read-only account.

```ini
server=192.168.1.50
share=PS1
username=reader
password=replace-locally
```

An optional `domain=` line is supported. Only the matching server and share use this account. Other shares use guest access. The file holds a plaintext password. Restrict access and keep it out of backups shared with others, screenshots and commits. Never include credentials in an address. A malformed account file can prevent SMB mounts. Remove the file and restart to return to guest mode.

## Console checks

- Start a game present only on the share. Check audio, a cutscene, a level change and a local save. Return to the library and launch again.
- Check a CHD and a multi-track CUE/BIN game separately. Verify any existing NFS and local games still load.
- If a mount fails, record the exact message, share layout and whether the same share works in another client. Remove private information before sharing logs.

## Build

Run the [PS5 NASBridge workflow](.github/workflows/build.yml) with recursive submodules. It builds the pinned libsmb2 client from source with the NASBridge compatibility files before running make. A bare make requires the same client/include and client/libsmb2.a prerequisites. The artifact contains PPSA98510.zip. CI checks helper tests, compilation, ZIP integrity, executable presence, title, version and icon. Console testing is separate.

The guest transport is adapted from [PS5SX2-NASBridge](https://github.com/Finaldarkleaf/PS5SX2-NASBridge). The PS5 client uses [libsmb2](https://github.com/sahlberg/libsmb2/tree/3284118c1d94a09cbb87b2457e88dfca27c4fde5). Review dependency notices and relinking requirements before distribution.
