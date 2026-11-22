# Якщо щось не працює

## Збірка

| Що бачиш | Що робити |
|---|---|
| `Permission denied` при `./scripts/run.sh` | `chmod +x scripts/*.sh` |
| `bash\r: No such file or directory` | Файли зіпсовані Windows-кінцями рядків. У WSL: `sudo apt install dos2unix && dos2unix scripts/*.sh`. Надалі копіюй проєкт у `~`, а не працюй у `/mnt/c` |
| `cmake: command not found` | Ubuntu / WSL: `sudo apt install cmake build-essential`. macOS: `brew install cmake` |
| `MAVSDK не знайдено: збираю тільки plan і tests` | Для уроків 1–3 — нормально. Для 4–5 встанови MAVSDK (урок 0) |
| `make: *** No rule to make target 'fly'` | Те саме: MAVSDK не знайдено, тому `fly` не збирається |
| macOS: MAVSDK встановлено, але не знаходиться | `brew info mavsdk` — перевір, що встановлено. `rm -rf build` і знову `./scripts/run.sh ...` |
| `error while loading shared libraries: libmavsdk.so` | Linux / WSL: `sudo ldconfig` |

## Карта

| Що бачиш | Що робити |
|---|---|
| `рядок N: довжина ..., а має бути ...` | Усі рядки карти однакові за довжиною. Пробіл у кінці рядка теж символ! |
| `невідомий символ` | Дозволені тільки `.`, `#`, `S` і великі латинські літери цілей. Кирилична `А` ≠ латинська `A` |
| `До цілі не долетіти` | Шляху немає. Спробуй буфер 0: `plan maps/... 0`. Якщо і так немає — зона справді все закриває |
| `не вдалося відкрити файл` | Запускай з папки `code/`, шлях до карти — `maps/...` |

## Симулятор і політ

| Що бачиш | Що робити |
|---|---|
| `Не знайдено папку ArduPilot` | ArduPilot не в `~/ardupilot`. macOS: `ARDUPILOT_DIR=/шлях/до/ardupilot ./scripts/run_sitl.sh` |
| `Автопілот не знайдено. SITL запущений?` | Запусти `./scripts/run_sitl.sh` в іншому терміналі і дочекайся `SERIAL0 on TCP port 5760` |
| Mission Planner не підключається (Windows) | SITL працює в WSL? Порт `5760`, адреса `127.0.0.1`, тип `TCP` |
| `зліт поки не вдається` кілька разів | Нормально перші ~30 с. Якщо довше — дивись Messages у наземній станції |
| Дрон «застряг», `до точки` не зменшується | Можливо, увімкнувся failsafe (батарея / Lua RTL). Подивись режим польоту в наземній станції |
| Вартовий пише `у буфері` | Дрон проскочив поворот. Нормально при вітрі. Якщо часто — збільш буфер |
| Вартовий пише `У ЗАБОРОНЕНІЙ ЗОНІ` без вітру | Баг у плані чи координатах! Запусти `./scripts/run.sh tests` |
| `route.waypoints` не відкривається в Mission Planner | Шлях з Windows: `\\wsl$\Ubuntu\home\ІМ'Я\oblit-zon\code\route.waypoints` |

Не допомогло — покажи викладачу **останні 20 рядків** терміналу і карту, на якій запускав.
