#!/bin/sh
# Makes the release files for Linux and Windows, in a container (needs Docker):
#   port/build-release/monsterparty-VERSION-linux-x86_64.tar.gz
#   port/build-release/monsterparty-VERSION-windows-x64.zip
# VERSION is the one in CMakeLists.txt's project() line. Usage: ./release.sh
# (.github/workflows/release.yml runs this too, when a version tag is pushed.)
set -eu
cd "$(dirname "$0")"

if [ "${1:-}" != --in-container ]; then
    docker build -t monsterparty-build -f cmake/release.Dockerfile cmake
    repo=$(cd .. && pwd)
    exec docker run --rm -u "$(id -u):$(id -g)" -e HOME=/tmp -v "$repo:/src" -w /src/port \
        monsterparty-build ./release.sh --in-container
fi

version=$(sed -n 's/^project(.* VERSION \([0-9.]*\).*/\1/p' CMakeLists.txt)
out=build-release
linux=monsterparty-${version:?}-linux-x86_64
windows=monsterparty-${version:?}-windows-x64
mkdir -p "$out"
# start the packages afresh, so nothing left over from an earlier build gets in
rm -rf "${out:?}/linux/${linux:?}" "${out:?}/windows/${windows:?}"

# both at once, with half the processors each
jobs=$(( ($(nproc) + 1) / 2 ))
(cmake -S . -B "$out/linux" -DMP_PORTABLE=ON && cmake --build "$out/linux" -j "$jobs" --target portable_tar) &
linux_pid=$!
(cmake -S . -B "$out/windows" -DMP_PORTABLE=ON -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/mingw-w64-x86_64.cmake" &&
    cmake --build "$out/windows" -j "$jobs" --target portable_zip) &
windows_pid=$!
failed=0
wait "$linux_pid" || failed=1
wait "$windows_pid" || failed=1
[ "$failed" = 0 ] || { echo "a build failed" >&2; exit 1; }

# checks: no ROMs in the packages, nothing newer than Ubuntu 22.04's glibc, no DLLs to ship
if find "$out/linux/$linux" "$out/windows/$windows" -iname '*.nes' | grep .; then echo "a ROM is in the package" >&2; exit 1; fi
glibc=$(objdump -T "$out/linux/$linux/monsterparty" | grep -o 'GLIBC_[0-9.]*' | sort -uV | tail -1)
[ "$(printf '%s\nGLIBC_2.35\n' "$glibc" | sort -V | tail -1)" = GLIBC_2.35 ] || { echo "needs $glibc" >&2; exit 1; }
if x86_64-w64-mingw32-objdump -p "$out/windows/$windows/monsterparty.exe" | grep -iE 'DLL Name: (lib|SDL)'; then echo "needs a DLL that isn't in the package" >&2; exit 1; fi

mv "$out/linux/$linux.tar.gz" "$out/windows/$windows.zip" "$out/"
ls -l "$out/$linux.tar.gz" "$out/$windows.zip"
