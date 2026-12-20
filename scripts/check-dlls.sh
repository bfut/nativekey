# USAGE
#     ./scripts/check-dlls.sh                      # defaults to build-win/nativekey.exe
#     ./scripts/check-dlls.sh path/to/some.exe     # or explicit path

#!/usr/bin/env bash
set -euo pipefail

EXE="${1:-build-win/nativekey.exe}"

# Whitelist: Windows system DLLs that ship with every Windows install.
# Case-insensitive; extend this list if you deliberately add a new dependency.
ALLOWED=(
    gdi32.dll
    kernel32.dll
    msvcrt.dll
    opengl32.dll
    shell32.dll
    user32.dll
    ws2_32.dll
)

if [[ ! -f "$EXE" ]]; then
    echo "FAIL: $EXE not found" >&2
    exit 1
fi

# Extract DLL names, normalize to lowercase, sort, dedupe.
mapfile -t found < <(
    x86_64-w64-mingw32-objdump -p "$EXE" \
        | awk '/DLL Name:/ {print tolower($3)}' \
        | sort -u
)

status=0

# Fail on any DLL not in the whitelist.
for dll in "${found[@]}"; do
    hit=0
    for allowed in "${ALLOWED[@]}"; do
        [[ "$dll" == "$allowed" ]] && { hit=1; break; }
    done
    if [[ $hit -eq 0 ]]; then
        echo "FAIL: unexpected dependency: $dll"
        status=1
    fi
done

if [[ $status -eq 0 ]]; then
    echo "PASS: all dependencies are Windows system DLLs (${#found[@]} total)"
fi

exit $status
