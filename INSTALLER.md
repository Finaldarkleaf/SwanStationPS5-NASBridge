# Offline installation · v1.0.1

The installer contains the entire Build #20 application including the Disc Swan artwork. No separate ZIP transfer is needed. The PS5 still needs the homebrew environment described in the README and a compatible ELF loader. Close SwanStation before installing or restoring.

1. Copy your existing `/data/homebrew/PPSA98510` and `/data/SwanStationPS5` to independent storage first. Both editions share this ID.
2. Run **SwanStationPS5-NASBridge.elf** once. Wait for a completion notification. Check the newest line of `/data/SwanStation-NASBridge/logs/install.txt` for `install [0]`. Do not interrupt the transfer or power off during installation.
3. Refresh ShadowMountPlus or restart the console if needed. Open the dashboard tile and verify the shelf, network share, saves and sign-in.

The installer verifies staged files before switching folders. An upgrade retains the previous application in `/data/SwanStation-NASBridge/backup`. Fresh installations have no backup. Existing data files and directory permissions are left alone. Newly created emulator data directories use 0777 for cross-user writes. Other local users with access could replace files there. Use a trusted console. The separate backup and log parent is created with 0700.

## Recovery

Run **Restore-SwanStationPS5.elf** only to return to the previous application. Check for `restore [0]`. When replacing an active installer copy, the newer app is retained in the backup slot. This operation does not revert game data or settings. Move an occupied backup to independent storage before another upgrade. If an operation is interrupted, preserve the backup, `.swap` and `/data/homebrew/.swan-stage` for inspection. Never delete the emulator data folder to troubleshoot an install.

## Rebuild

With LLVM 18 and the PS5 payload SDK v0.44 environment from the installer workflow, put the Build #20 package at `dist/PPSA98510.zip` and run `bash installer/build.sh` from a clean checkout on Ubuntu 24.04. The GitHub test workflow uses a temporary Actions artifact. Once it expires, use the PPSA98510.zip in the v1.0.1 release bundle or rebuild it using the main workflow.
