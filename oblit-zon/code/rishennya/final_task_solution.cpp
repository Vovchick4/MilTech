// РОЗВ'ЯЗОК підсумкового завдання — ДЛЯ ВИКЛАДАЧА.
// Не викладай цей файл у публічний репозиторій до захисту проєктів.
//
//   ./scripts/run.sh final_task_solution 2>/dev/null

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include <mavsdk/mavsdk.hpp>
#include <mavsdk/plugins/action/action.hpp>
#include <mavsdk/plugins/telemetry/telemetry.hpp>

#include "../flight.hpp"
#include "../grid.hpp"
#include "../pathfinding.hpp"
#include "../route.hpp"

using namespace mavsdk;

const float ALTITUDE_M = 30.0f;
const int BUFFER_CELLS = 1;
const float MIN_BATTERY = 35.0f;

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
    for (const auto& entry : grid.targets) {
        remaining.push_back(Target{entry.first, entry.second});
    }

    // ---- TODO 1: порядок облітання — щоразу найближча за BFS ціль ----
    std::vector<Target> order;
    Cell from = grid.start;
    while (!remaining.empty()) {
        std::vector<std::vector<int>> dist = distances_from(safe, from);
        int best = -1;
        for (size_t i = 0; i < remaining.size(); i++) {
            int d = dist[remaining[i].cell.row][remaining[i].cell.col];
            if (d == -1) {
                continue;
            }
            if (best == -1 || d < dist[remaining[best].cell.row][remaining[best].cell.col]) {
                best = static_cast<int>(i);
            }
        }
        if (best == -1) {
            for (const Target& t : remaining) {
                std::cout << "Ціль " << t.name << " недосяжна в обхід зон — пропускаємо\n";
            }
            break;
        }
        order.push_back(remaining[best]);
        from = remaining[best].cell;
        remaining.erase(remaining.begin() + best);
    }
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

    Cell here = grid.start;
    int visited = 0;
    for (const Target& target : order) {
        // ---- TODO 2: перевірка заряду перед кожним перельотом ----
        float battery = telemetry.battery().remaining_percent;
        if (battery < MIN_BATTERY) {
            std::cout << "Заряд " << battery << "% < " << MIN_BATTERY << "% — далі не летимо, повертаємось\n";
            break;
        }

        // ---- TODO 3: шлях до цілі ----
        std::vector<Cell> path = find_path(safe, here, target.cell);
        if (path.empty()) {
            std::cout << "До " << target.name << " шляху немає — пропускаємо\n";
            continue;
        }
        std::vector<Cell> turns = keep_turns(path);
        std::cout << "\n--- До цілі " << target.name << ": " << path_length_m(grid, turns) << " м ---\n";

        // ---- TODO 4: політ і звіт ----
        if (!fly_route(action, telemetry, grid, home, altitude_amsl, turns, guard)) {
            return 1;
        }
        here = target.cell;
        visited++;
        std::cout << "Ціль " << target.name << ": висота " << telemetry.position().relative_altitude_m
                  << " м, заряд " << telemetry.battery().remaining_percent << "%\n";
    }

    // ---- TODO 5: додому безпечним шляхом (НЕ RTL) і посадка ----
    std::vector<Cell> home_path = find_path(safe, here, grid.start);
    std::cout << "\n--- Додому ---\n";
    if (home_path.empty()) {
        std::cout << "Шляху додому немає?! Сідаємо тут.\n";
    } else if (!fly_route(action, telemetry, grid, home, altitude_amsl, keep_turns(home_path), guard)) {
        return 1;
    }
    land_and_wait(action, telemetry);

    std::cout << "\n===== ЗВІТ =====\nЦілей облетіли: " << visited << " з " << grid.targets.size() << "\n";
    guard.print_report();
    return 0;
}
