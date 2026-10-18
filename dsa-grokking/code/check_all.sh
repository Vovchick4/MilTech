#!/usr/bin/env bash
# Перевірити всі вправи одразу. Запуск з папки code/:  ./check_all.sh
cd "$(dirname "$0")"
mkdir -p .bin
for dir in lesson*; do
    for src in "$dir"/exercises.cpp "$dir"/project.cpp; do
        [ -f "$src" ] || continue
        out=".bin/$dir"
        if ! g++ -std=c++17 -Wall "$src" -o "$out" 2> ".bin/$dir.log"; then
            echo "$dir: ПОМИЛКА КОМПІЛЯЦІЇ (див. .bin/$dir.log)"
            continue
        fi
        echo "$dir: $("./$out" | tail -1)"
    done
done
