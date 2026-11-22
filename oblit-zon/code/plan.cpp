// Уроки 1–3. Планувальник маршруту — БЕЗ симулятора.
// Читає карту, шукає шлях від S до G в обхід зон, друкує його і записує файл маршруту
// для Mission Planner / QGroundControl.
//
// Запуск:
//   ./scripts/run.sh plan                          карта maps/lesson.txt, буфер 1 клітинка
//   ./scripts/run.sh plan maps/misto.txt           інша карта
//   ./scripts/run.sh plan maps/misto.txt 0         без буфера

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

#include "grid.hpp"
#include "pathfinding.hpp"
#include "route.hpp"

// Стандартний «дім» симулятора ArduPilot (аеродром CMAC, Австралія).
// Якщо запускаєш SITL з іншим HOME_LOC — постав сюди ті самі координати.
const GeoPoint SITL_HOME{-35.363262, 149.165237};
const float ALTITUDE_M = 30.0f;

int main(int argc, char** argv)
{
    std::string map_path = argc > 1 ? argv[1] : "maps/lesson.txt";
    int margin = argc > 2 ? std::atoi(argv[2]) : 1;

    // ---- Урок 1: карта ----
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
    Cell goal = grid.targets['G'];
    std::cout << "Карта " << map_path << ": " << grid.rows << " x " << grid.cols << " клітинок, 1 клітинка = "
              << grid.cell_m << " м (" << grid.cols * grid.cell_m << " x " << grid.rows * grid.cell_m << " м)\n";
    print_grid(grid);

    Offset straight = cell_offset(grid, goal);
    std::cout << "\nЦіль G: " << straight.north_m << " м на північ, " << straight.east_m << " м на схід від дому\n";

    // ---- Урок 3: буфер навколо зон ----
    Grid safe = add_buffer(grid, margin);
    if (margin > 0) {
        std::cout << "\nКарта з буфером " << margin << " клітинка(и) навколо зон ('+'):\n";
        print_grid(safe);
    }

    // ---- Урок 2: пошук шляху ----
    std::vector<Cell> path = find_path(safe, grid.start, goal);
    if (path.empty()) {
        std::cout << "\nДо цілі не долетіти: шляху в обхід зон немає. Політ скасовано.\n";
        return 2;
    }
    std::cout << "\nНайкоротший шлях: " << path.size() - 1 << " кроків\n";
    print_grid(safe, path);

    // ---- Урок 3: точки повороту і метри ----
    std::vector<Cell> turns = keep_turns(path);
    std::cout << "\nТочки маршруту для дрона (тільки повороти): " << turns.size() << "\n";
    for (size_t i = 0; i < turns.size(); i++) {
        Offset o = cell_offset(grid, turns[i]);
        std::cout << "  " << i << ": клітинка (" << turns[i].row << ", " << turns[i].col << ")  ->  " << o.north_m
                  << " м північ, " << o.east_m << " м схід\n";
    }
    double straight_m = std::sqrt(straight.north_m * straight.north_m + straight.east_m * straight.east_m);
    std::cout << "Довжина маршруту: " << path_length_m(grid, turns) << " м (навпростець було б " << straight_m
              << " м, але там зона)\n";

    // У файл — без першої точки: це сам дім, він і так записаний як рядок 0.
    if (write_waypoints_file("route.waypoints", grid, SITL_HOME, ALTITUDE_M,
                             std::vector<Cell>(turns.begin() + 1, turns.end()))) {
        std::cout << "\nМаршрут записано в route.waypoints — відкрий у Mission Planner або QGroundControl\n";
    }
    return 0;
}
