#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
version="$(cat VERSION)"
[[ "$version" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || { echo "Invalid version"; exit 1; }
toolchain="${LLVM_MINGW_DIR:-$PWD/.toolchain}"
if [[ ! -x "$toolchain/bin/x86_64-w64-mingw32-clang" ]]; then
  curl --fail --location --retry 3 --output .toolchain.tar.xz https://github.com/mstorsjo/llvm-mingw/releases/download/20261215/llvm-mingw-20261215-ucrt-ubuntu-22.04-x86_64.tar.xz
  printf '%s  %s\n' '7f4e94c4c3a22644d55d161c15c3c0cb4aae2373a83af87e460bb8c0af7058be' .toolchain.tar.xz | sha256sum --check
  mkdir -p "$toolchain"
  tar -xJf .toolchain.tar.xz --strip-components=1 -C "$toolchain"
fi
mkdir -p dist
base64 -d src/icon.ico.base64 > src/icon.ico
(
  cd src
  "$toolchain/bin/x86_64-w64-mingw32-windres" resources.rc -O coff -o resources.o
  "$toolchain/bin/x86_64-w64-mingw32-clang" -Wall -Wextra -Werror -O2 -municode -mwindows main.c resources.o -o ../dist/LumaDock.exe -luser32 -lgdi32 -lshell32 -ldwmapi
)
file dist/LumaDock.exe | grep -E 'PE32\+.*GUI.*x86-64'
(cd dist && sha256sum LumaDock.exe > SHA256SUMS.txt)
python3 - "$version" <<'PY'
import sys,zipfile
from pathlib import Path
version=sys.argv[1]
path=Path('dist')/f'LumaDock-{version}.zip'
with zipfile.ZipFile(path,'w',zipfile.ZIP_DEFLATED) as z:
 for p in ['dist/LumaDock.exe','dist/SHA256SUMS.txt','README.md']:
  z.write(p,Path(p).name)
 for n in ['main.c','resources.rc','icon.ico','app.manifest']:
  z.write('src/'+n,'source/'+n)
with zipfile.ZipFile(path) as z:
 assert z.testzip() is None
PY
