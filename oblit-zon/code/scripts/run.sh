#!/usr/bin/env bash
# Зібрати і запустити одну програму проєкту.
#   ./scripts/run.sh tests
#   ./scripts/run.sh plan maps/misto.txt
#   ./scripts/run.sh fly 2>/dev/null
# (виконувати з папки code/)
set -e
cd "$(dirname "$0")/.."
if [ -z "$1" ]; then
  echo "Вкажи програму: plan, tests, fly, final_task"
  exit 1
fi
PROGRAM="$1"
shift
EXTRA=""
# macOS + Homebrew на Apple Silicon ставить бібліотеки в /opt/homebrew
[ -d /opt/homebrew ] && EXTRA="-DCMAKE_PREFIX_PATH=/opt/homebrew"
cmake -S . -B build $EXTRA > /dev/null
cmake --build build --target "$PROGRAM"
echo "================ запуск $PROGRAM ================"
./build/"$PROGRAM" "$@"
