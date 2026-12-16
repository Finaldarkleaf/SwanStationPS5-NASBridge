# SwanStationPS5-NASBridge v1.0.0

Play PS1 disc backups over a read-only SMB share. This first NASBridge release adds faster large-library browsing, regional scan reports, automatic multi-disc grouping and the Disc Swan theme to darkxex’s SwanStationPS5.

**Back up first.** This fork replaces SwanStationPS5 under the same title ID, `PPSA98510`. Close the emulator and copy your app and data folders to independent storage.

- **SwanStationPS5-NASBridge.elf** installs the complete app offline. Run once with your PS5 ELF loader. An upgrade keeps one previous app backup.
- **SwanStationPS5-NASBridge-v1.0.0.zip** includes the installer, restore ELF, manual app ZIP, checksums, instructions and notices. Use the restore tool only to roll back an upgrade.
- **SHA256SUMS** verifies the standalone installer and full ZIP. The ZIP includes separate checksums for its contents.

Use a compatible PS5 homebrew setup with ShadowMountPlus. New emulator data directories allow writes by other local users. Use a trusted console. See the [installer guide](https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/blob/v1.0.0/INSTALLER.md) and [SMB setup](https://github.com/Finaldarkleaf/SwanStationPS5-NASBridge/blob/v1.0.0/NASBRIDGE.md).

Console tests covered fresh installation, upgrade, restore, guest SMB, disc swapping, saves and RetroAchievements. Named SMB accounts and NFS were not retested. Serial numbers may appear after the first launch. No games or BIOS dumps are included.

Thanks to darkxex, the SwanStation contributors and the libsmb2 project. See THIRD_PARTY_NOTICES.md for credits and licensing.