// Урок 4. Політ в обхід зон у симуляторі.
// План: карта -> буфер -> BFS -> точки повороту -> зліт -> маршрут до G -> назад тим самим
// шляхом -> посадка вдома. Вартовий увесь час перевіряє, чи дрон не в зоні.
//
// Запуск (SITL уже працює):
//   ./scripts/run.sh fly 2>/dev/null
//   ./scripts/run.sh fly maps/misto.txt 2>/dev/null

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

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

int main(int argc, char** argv)
{
    std::string map_path = argc > 1 ? argv[1] : "maps/lesson.txt";

    // ---- 1. Плануємо ДО зльоту. Немає шляху — навіть не злітаємо. ----
    Grid grid;
    std::string error;
    if (!load_grid(map_path, grid, error)) {
        std::cout << "Помилка в карті: " << error << "\n";
        return 1;
    }
    if (grid.targets.count('G') == 0) {
        std::cout << "На карті немає цілі G\n";
        return 1;
    }
    Grid safe = add_buffer(grid, BUFFER_CELLS);
    std::vector<Cell> path = find_path(safe, grid.start, grid.targets['G']);
    if (path.empty()) {
        std::cout << "Шляху до G в обхід зон немає. Політ скасовано.\n";
        return 2;
    }
    std::vector<Cell> turns = keep_turns(path);
    std::cout << "Маршрут: " << turns.size() - 1 << " точок, " << path_length_m(grid, turns) << " м\n";
    print_grid(safe, path);

    // ---- 2. Підключення до дрона ----
    Mavsdk mavsdk{Mavsdk::Configuration{ComponentType::GroundStation}};
    mavsdk.add_any_connection("tcpout://127.0.0.1:5762");
    auto system = mavsdk.first_autopilot(10.0);
    if (!system) {
        std::cout << "Автопілот не знайдено. SITL запущений?\n";
        return 1;
    }
    Telemetry telemetry{system.value()};
    telemetry.set_rate_position(2.0);
    Action action{system.value()};

    std::cout << "Чекаємо GPS...\n";
    while (!telemetry.health().is_home_position_ok || std::isnan(telemetry.position().latitude_deg)) {
        wait_seconds(1);
    }
    Telemetry::Position home_pos = telemetry.position();
    GeoPoint home{home_pos.latitude_deg, home_pos.longitude_deg};
    float altitude_amsl = home_pos.absolute_altitude_m + ALTITUDE_M;
    std::cout << "GPS готовий. Дім (клітинка S): " << home.lat << ", " << home.lon << "\n";

    // Файл маршруту з СПРАВЖНІМ домом — щоб відкрити в Mission Planner / QGC.
    write_waypoints_file("route.waypoints", grid, home, ALTITUDE_M,
                         std::vector<Cell>(turns.begin() + 1, turns.end()));

    FlightGuard guard;
    guard.original = &grid;
    guard.buffered = &safe;
    guard.home = home;

    // ---- 3. Політ ----
    if (!arm_and_takeoff(action, telemetry, ALTITUDE_M)) {
        return 1;
    }

    std::cout << "\n--- Летимо до G ---\n";
    if (!fly_route(action, telemetry, grid, home, altitude_amsl, turns, guard)) {
        return 1;
    }
    std::cout << "Ціль G досягнута! Висимо 5 секунд...\n";
    wait_seconds(5);

    // Додому — НЕ через RTL! RTL летить навпростець і перетне зони.
    // Летимо тим самим безпечним шляхом у зворотному порядку.
    std::cout << "\n--- Повертаємось додому тим самим шляхом ---\n";
    std::vector<Cell> back(turns.rbegin(), turns.rend());
    if (!fly_route(action, telemetry, grid, home, altitude_amsl, back, guard)) {
        return 1;
    }

    land_and_wait(action, telemetry);
    guard.print_report();
    return 0;
}
