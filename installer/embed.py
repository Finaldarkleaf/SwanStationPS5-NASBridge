# SPDX-License-Identifier: GPL-3.0-or-later
import json, pathlib, zipfile, hashlib
from pathlib import Path

app = Path("payload/PPSA98510")
with zipfile.ZipFile("dist/PPSA98510.zip") as archive:
    assert archive.testzip() is None
    for name in archive.namelist():
        p = pathlib.PurePosixPath(name)
        assert p.parts[0]=="PPSA98510" and ".." not in p.parts and "\\" not in name
    archive.extractall("payload")
meta=json.loads((app/"sce_sys/param.json").read_text())
assert meta["titleId"]=="PPSA98510" and meta["contentVersion"]=="01.006.010"
assert meta["localizedParameters"]["en-US"]["titleName"]=="SwanStationPS5-NASBridge"
for name in ["eboot.bin","sce_sys/icon0.png","sce_sys/pic0.dds","sce_sys/pic1.dds"]:
    assert (app/name).stat().st_size
(app/".swan-100-rc3").write_text(hashlib.sha256(Path("dist/PPSA98510.zip").read_bytes()).hexdigest())
asm=['.section .rodata']
hdr=[]
files=[]
dirs=[]
for path in sorted(app.rglob("*")):
    rel=json.dumps("/"+path.relative_to(app).as_posix(),ensure_ascii=False)
    if path.is_dir():
        dirs.append("STAGE "+rel)
        continue
    i=len(files)
    asm.extend([f'.globl sw{i},end{i}',f'sw{i}:',f'.incbin {json.dumps(str(path))}',f'end{i}:'])
    hdr.append(f'extern const unsigned char sw{i}[],end{i}[];')
    files.append(f'{{STAGE {rel},sw{i},end{i}}}')
hdr.append('static const char *const dirs[]={'+','.join(dirs)+'};')
hdr.append('static const struct Asset files[]={'+','.join(files)+'};')
Path("manifest.h").write_text("\n".join(hdr)+"\n")
Path("assets.S").write_text("\n".join(asm)+"\n")
print(len(files),"files",len(dirs),"folders")
