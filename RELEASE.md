# SwanStationPS5-NASBridge v1.0.1

**Install this update manually once.** Earlier builds can offer the original SwanStationPS5 instead. Close SwanStation, back up your app and data, and move any existing `/data/SwanStation-NASBridge/backup` to safe storage before running the ELF. Keep your settings.

- The built-in updater now checks NASBridge releases and opens the app ZIP inside the full bundle.
- Use **R1 + Options** instead of L3 + R3 for the in-game menu. Your hold time and custom touchpad shortcuts stay the same.
- About shows the NASBridge version and GitHub QR code. The X link is removed.

- **SwanStationPS5-NASBridge.elf** installs the complete app offline. Run once with your PS5 ELF loader. An upgrade keeps one previous app backup.
- **SwanStationPS5-NASBridge-v1.0.1.zip** includes the installer, restore ELF, manual app ZIP, checksums, instructions and notices. Use the restore tool only to roll back an upgrade.
- **SHA256SUMS** verifies the standalone installer and full ZIP. The ZIP includes separate checksums for its contents.

Use a compatible PS5 homebrew setup with ShadowMountPlus. New emulator data directories allow writes by other local users. Use a trusted console. See the [installer guide](https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/blob/v1.0.1/INSTALLER.md) and [SMB setup](https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/blob/v1.0.1/NASBRIDGE.md).

Build #20 passed automated build checks. The new updater and shortcut still need PS5 verification. No games or BIOS dumps are included.

Thanks to darkxex, the SwanStation contributors and the libsmb2 project. See THIRD_PARTY_NOTICES.md for credits and licensing.