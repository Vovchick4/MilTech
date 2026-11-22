# Урок 0. Встановлення (Windows / macOS / Linux)

## Якщо ти вже пройшов `ardupilot-novachky`

У тебе вже є все: SITL, MAVSDK, наземна станція. Просто скопіюй папку проєкту (крок 2 для своєї
системи) і переходь до **перевірки** внизу.

## Що потрібно

| Що | Навіщо | Потрібно для уроків |
|---|---|---|
| Компілятор C++ (g++ або clang) + CMake | збирати код | 1–5 |
| ArduPilot SITL | симулятор дрона | 4–5 |
| MAVSDK | C++ бібліотека для керування дроном | 4–5 |
| Mission Planner або QGroundControl | бачити дрон і маршрут на карті | 3–5 |

---

## Windows

На Windows увесь код і симулятор працюють у **WSL Ubuntu** (Linux усередині Windows), а
Mission Planner — звичайна програма Windows.

**Крок 1.** WSL, ArduPilot і MAVSDK — як в `ardupilot-novachky`, урок 1 (Windows, кроки 1–3).
Коротко, **PowerShell (адмін):** `wsl --install -d Ubuntu`, перезавантажити; далі в **Ubuntu**
запустити `bash scripts/install_ubuntu.sh` з папки `ardupilot-novachky/code`.

**Крок 2.** Скопіювати проєкт **всередину** Ubuntu. **Ubuntu:**

```bash
cd ~
cp -r /mnt/c/Users/ТВОЄ_ІМ'Я/Downloads/oblit-zon .
cd ~/oblit-zon/code
chmod +x scripts/*.sh
```

> Не працюй прямо в `/mnt/c/...`: там збірка в рази повільніша, а скрипти можуть не
> запускатися через інші символи кінця рядка Windows.

**Крок 3.** Mission Planner: <https://ardupilot.org/planner/docs/mission-planner-installation.html>.
Підключення: вгорі праворуч `TCP` -> `Connect` -> `127.0.0.1` -> `5760`.

**Де лежать файли WSL для Windows-програм.** Файл маршруту з уроку 3 Mission Planner
відкриває за адресою:

```
\\wsl$\Ubuntu\home\ТВОЄ_ІМ'Я_В_UBUNTU\oblit-zon\code\route.waypoints
```

(Можна вставити цей шлях прямо у вікно вибору файлу.)

## macOS

Усе працює нативно, без WSL. Mission Planner на Mac нестабільний — використовуємо
**QGroundControl**.

**Крок 1.** Інструменти, ArduPilot, MAVSDK — як в `ardupilot-lesson/03_macos.md` (розділи 3.1–3.4).
Коротко, **Термінал:**

```bash
xcode-select --install
brew install cmake ninja git mavsdk
```

і ArduPilot: `git clone --recurse-submodules ...`, `Tools/environment_install/install-prereqs-mac.sh -y`,
`./waf configure --board sitl && ./waf copter`.

**Крок 2.** Проєкт:

```bash
cp -r ~/Downloads/oblit-zon ~/oblit-zon
cd ~/oblit-zon/code
chmod +x scripts/*.sh
```

**Крок 3.** QGroundControl (`.dmg`): <https://docs.qgroundcontrol.com/master/en/qgc-user-guide/getting_started/download_and_install.html>.
Підключення: Application Settings -> Comm Links -> Add -> Type `TCP`, `127.0.0.1`, порт `5760`.

**Особливості macOS:**

- Якщо ArduPilot лежить не в `~/ardupilot`, запускай симулятор так:
  `ARDUPILOT_DIR=~/Documents/GitHub/ardupilot ./scripts/run_sitl.sh`
- Перший запуск симулятора — macOS спитає про вхідні мережеві з'єднання -> **Allow**.
- `run.sh` сам підказує CMake шлях `/opt/homebrew` (Apple Silicon), де brew ставить MAVSDK.

## Linux (Ubuntu 22.04 / 24.04)

Те саме, що в Windows-кроці 1, тільки без WSL — одразу в терміналі:

```bash
cd ardupilot-novachky/code && bash scripts/install_ubuntu.sh
cp -r ~/Downloads/oblit-zon ~/oblit-zon && cd ~/oblit-zon/code && chmod +x scripts/*.sh
```

Наземна станція — **QGroundControl** (AppImage): <https://docs.qgroundcontrol.com/master/en/qgc-user-guide/getting_started/download_and_install.html>.
Перед першим запуском: `chmod +x QGroundControl*.AppImage`.

---

## Перевірка (усі системи)

З папки `oblit-zon/code`:

```bash
./scripts/run.sh tests
```

**Що маєш побачити:** збірка, а потім 24 рядки `[OK]` і `Усе працює!`.

Якщо MAVSDK ще не встановлено, при збірці буде рядок
`MAVSDK не знайдено: збираю тільки plan і tests (уроки 1–3)` — це нормально, уроки 1–3 можна
робити вже зараз.

Перевірка симулятора (для уроків 4–5):

```bash
./scripts/run_sitl.sh
```

**Що маєш побачити:** серед рядків — `SERIAL0 on TCP port 5760`. Підключи наземну станцію —
дрон з'явиться на карті (аеродром у Австралії — це стандартний «дім» симулятора).
Зупинити симулятор: `Ctrl+C`.
