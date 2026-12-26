set -euo pipefail
python3 installer/embed.py
clang-18 -I. -DDATA='"sandbox"' installer/install.c assets.S -o verify
clang-18 -DRESTORE -DDATA='"sandbox"' installer/install.c -o restore
app=sandbox/homebrew/PPSA98510
base=sandbox/SwanStation-NASBridge
data=sandbox/SwanStationPS5
reject(){ if "$@"; then exit 1; fi; }
mkdir sandbox
./verify
diff -r payload/PPSA98510 "$app"
test ! -e "$base/backup"
reject ./restore
reject ./verify
grep -F 'install [0]' "$base/logs/install.txt"
mv sandbox fresh-test
mkdir -p "$app/sce_sys" "$data/saves" "$data/states"
echo previous > "$app/.swan-100-rc3"
echo old > "$app/eboot.bin"
echo old > "$app/sce_sys/param.json"
echo extra > "$app/extra"
cp -a "$app" original
for file in saves/test states/test SwanStationPS5.ini retroachievements.ini; do echo keep > "$data/$file"; done
chmod 600 "$data/retroachievements.ini"
echo keep > sandbox/swanstation-smb.ini
sha256sum "$data"/*/test "$data"/*.ini sandbox/*.ini > preserved
ln -s saves "$data/bios"
reject ./verify
diff -r original "$app"
unlink "$data/bios"
./verify
diff -r original "$base/backup"
diff -r payload/PPSA98510 "$app"
sha256sum -c preserved
./restore
diff -r original "$app"
diff -r payload/PPSA98510 "$base/backup"
reject ./verify
sha256sum -c preserved
test "$(stat -c %a "$data/retroachievements.ini")" = 600
cc="$PS5_PAYLOAD_SDK/bin/prospero-clang"
"$cc" -I. installer/install.c assets.S -o dist/SwanStationPS5-NASBridge.elf
"$cc" -DRESTORE installer/install.c -o dist/Restore-SwanStationPS5.elf
cd dist
file *.elf
sha256sum *.elf PPSA98510.zip > SHA256SUMS
sha256sum -c SHA256SUMS
