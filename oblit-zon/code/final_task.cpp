// Урок 5. Підсумкове завдання: «Автономна місія в обхід заборонених зон».
//
// Що має зробити програма:
//   1. Прочитати maps/final.txt, додати буфер.                           (готово)
//   2. Визначити порядок облітання цілей A, B, C:                         (TODO 1)
//      щоразу летимо до НАЙБЛИЖЧОЇ за BFS (не навпростець!) цілі.
//   3. Злетіти.                                                           (готово)
//   4. Перед кожним перельотом перевірити заряд: < MIN_BATTERY — додому.  (TODO 2)
//   5. Знайти шлях до цілі; немає шляху — пропустити ціль.                (TODO 3)
//   6. Пролетіти, надрукувати звіт: назва, висота, заряд.                 (TODO 4)
//   7. Повернутися додому БЕЗПЕЧНИМ шляхом (не RTL!) і сісти.             (TODO 5)
//   8. Звіт: скільки цілей облетіли + звіт вартового.                     (готово)
//
// Усі потрібні функції вже є: distances_from, find_path, keep_turns, path_length_m,
// fly_route, land_and_wait. Дивись fly.cpp і уроки 2–4.
//
//   ./scripts/run.sh final_task 2>/dev/null

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include <mavsdk/mavsdk.hpp>
#include <mavsdk/plugins/action/action.hpp>
#include <mavsdk/plugins/telemetry/telemetry.hpp>

#include "flight.hpp"
#include "grid.hpp"
#include "pathfinding.hpp"
#include "route.hpp"

using namespace mavsdk;

const float ALTITUDE_M = 30.0f;
const int BUFFER_CELLS = 1;
const float MIN_BATTERY = 35.0f;   // % — нижче цього нову ціль не починаємо

struct Target {
    char name;
    Cell cell;
};

int main(int argc, char** argv)
{
    std::string map_path = argc > 1 ? argv[1] : "maps/final.txt";
    Grid grid;
    std::string error;
    if (!load_grid(map_path, grid, error)) {
        std::cout << "Помилка в карті: " << error << "\n";
        return 1;
    }
    Grid safe = add_buffer(grid, BUFFER_CELLS);
    std::cout << "Карта з буфером:\n";
    print_grid(safe);

    std::vector<Target> remaining;
    for (const auto& entry : grid.targets) {           // entry.first = літера, entry.second = клітинка
        remaining.push_back(Target{entry.first, entry.second});
    }

    // ---- TODO 1: порядок облітання ----
    // Поки remaining не порожній:
    //   - dist = distances_from(safe, from)          (from спочатку = grid.start)
    //   - знайди в remaining ціль з найменшим dist (dist == -1 — недосяжна, пропускай)
    //   - жодна не досяжна -> надрукуй які і break
    //   - додай її в order, from = її клітинка, видали з remaining (erase)
    std::vector<Target> order;
    Cell from = grid.start;
    (void)from;
    order = remaining;   // <- заглушка: облітати в алфавітному порядку. Заміни своїм кодом.

    if (order.empty()) {
        std::cout << "Жодна ціль недосяжна. Політ скасовано.\n";
        return 2;
    }
    std::cout << "Порядок: ";
    for (const Target& t : order) {
        std::cout << t.name << " ";
    }
    std::cout << "\n";

    Mavsdk mavsdk{Mavsdk::Configuration{ComponentType::GroundStation}};
    mavsdk.add_any_connection("tcpout://127.0.0.1:5762");
    auto system = mavsdk.first_autopilot(10.0);
    if (!system) {
        std::cout << "Автопілот не знайдено. SITL запущений?\n";
        return 1;
    }
    Telemetry telemetry{system.value()};
    telemetry.set_rate_position(2.0);
    telemetry.set_rate_battery(1.0);
    Action action{system.value()};

    std::cout << "Чекаємо GPS...\n";
    while (!telemetry.health().is_home_position_ok || std::isnan(telemetry.position().latitude_deg)) {
        wait_seconds(1);
    }
    Telemetry::Position home_pos = telemetry.position();
    GeoPoint home{home_pos.latitude_deg, home_pos.longitude_deg};
    float altitude_amsl = home_pos.absolute_altitude_m + ALTITUDE_M;

    FlightGuard guard;
    guard.original = &grid;
    guard.buffered = &safe;
    guard.home = home;

    if (!arm_and_takeoff(action, telemetry, ALTITUDE_M)) {
        return 1;
    }

    Cell here = grid.start;   // де дрон зараз (клітинка)
    int visited = 0;
    for (const Target& target : order) {
        // ---- TODO 2: заряд ----
        // telemetry.battery().remaining_percent < MIN_BATTERY -> надрукуй і break

        // ---- TODO 3: шлях ----
        // path = find_path(safe, here, target.cell); порожній -> надрукуй і continue
        // turns = keep_turns(path)

        // ---- TODO 4: політ і звіт ----
        // fly_route(...) повернув false -> return 1
        // here = target.cell; visited++;
        // надрукуй: "Ціль A: висота ... м, заряд ...%"
        (void)target;
    }

    // ---- TODO 5: додому ----
    // НЕ action.return_to_launch() — він летить навпростець через зони!
    // Шлях від here до grid.start через find_path, політ fly_route, потім land_and_wait.
    (void)here;
    (void)altitude_amsl;
    land_and_wait(action, telemetry);   // <- заглушка: сідає там, де є. Заміни.

    std::cout << "\n===== ЗВІТ =====\nЦілей облетіли: " << visited << " з " << grid.targets.size() << "\n";
    guard.print_report();
    return 0;
}
