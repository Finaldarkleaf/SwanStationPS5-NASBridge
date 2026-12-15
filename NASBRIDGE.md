# SwanStationPS5-NASBridge • SMB test build

This development build uses the original title ID `PPSA98510`. Back up the existing application and saves before installing over it. Keep a known working build for rollback.

## Connect a guest share

Use an existing read-only guest share on a trusted LAN. This test build accepts IPv4 addresses and guest access only. Keep passwords out of addresses, logs and screenshots. Leave server security settings unchanged if guest access is disabled.

1. Put each game in its own subfolder, for example `PS1/Ridge Racer/disc.chd`. Keep a CUE and its matching BIN files together.
2. Open **Settings → System → NFS shares**. The existing field handles both protocols. Enter `smb://192.168.1.50/PS1` with your server address and actual share name. A subfolder is optional, as in `smb://192.168.1.50/Games/PS1`.
3. Keep any existing NFS addresses and separate entries with a semicolon. Apply and let the library refresh. Restart the app to verify persistence. Network messages may still say NFS.

## Console checks

- Start a game present only on the share. Check audio, a cutscene, a level change and a local save. Return to the library and launch again.
- Check a CHD and a multi-track CUE/BIN game separately. Verify any existing NFS and local games still load.
- If a mount fails, record the exact message, share layout and whether the same share works in another client. Remove private information before sharing logs.

## Build

Run the PS5 SMB-test workflow. It builds the pinned libsmb2 client from source with the NASBridge compatibility files before running make. A bare make requires the same client/include and client/libsmb2.a prerequisites. The artifact contains PPSA98510.zip. Passing CI checks compilation and ZIP integrity only.

The guest transport is adapted from [PS5SX2-NASBridge](https://github.com/Finaldarkleaf/PS5SX2-NASBridge). The PS5 client uses [libsmb2](https://github.com/sahlberg/libsmb2/tree/3284118c1d94a09cbb87b2457e88dfca27c4fde5). Review dependency notices and relinking requirements before distribution.
