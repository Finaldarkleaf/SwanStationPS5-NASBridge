# SwanStationPS5-NASBridge • SMB test build

This development build uses the original title ID `PPSA98510`. Back up the existing application and saves before installing over it. Keep a known working build for rollback.

## Test 6 network settings

Open **Settings → System → SMB shares**. Existing guest addresses carry over. Enter an IPv4 address such as `smb://192.168.1.50/PS1` and use semicolons between shares. NFS addresses have their own entry. **Network status** shows the last mount result. Restart after changing account details.

CHDs can sit directly in USA, EU and Japan directories. Folder names supply regions until the serial is known. Keep related CUE and BIN files together.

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

Run the PS5 SMB-test6 workflow. It builds the pinned libsmb2 client from source with the NASBridge compatibility files before running make. A bare make requires the same client/include and client/libsmb2.a prerequisites. The artifact contains PPSA98510.zip. Passing CI checks compilation and ZIP integrity only.

The guest transport is adapted from [PS5SX2-NASBridge](https://github.com/Finaldarkleaf/PS5SX2-NASBridge). The PS5 client uses [libsmb2](https://github.com/sahlberg/libsmb2/tree/3284118c1d94a09cbb87b2457e88dfca27c4fde5). Review dependency notices and relinking requirements before distribution.
