// Автоматичні перевірки планувальника. Запускай після КОЖНОЇ зміни в grid / pathfinding / route.
//   ./scripts/run.sh tests
// Усі рядки мають бути [OK]. Симулятор не потрібен.

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "grid.hpp"
#include "pathfinding.hpp"
#include "route.hpp"

int g_failed = 0;
void check(bool ok, const std::string& name)
{
    std::cout << (ok ? "[OK]   " : "[FAIL] ") << name << "\n";
    if (!ok) {
        g_failed++;
    }
}

// Зібрати Grid прямо з рядків (без файлу).
Grid make_grid(const std::vector<std::string>& rows, double cell_m = 10.0)
{
    std::string path = "test_map.tmp";
    std::ofstream file(path);
    file << "CELL " << cell_m << "\n";
    for (const std::string& r : rows) {
        file << r << "\n";
    }
    file.close();
    Grid grid;
    std::string error;
    load_grid(path, grid, error);
    std::remove(path.c_str());
    return grid;
}

bool path_is_valid(const Grid& grid, const std::vector<Cell>& path)
{
    for (size_t i = 0; i < path.size(); i++) {
        if (!grid.is_free(path[i])) {
            return false;                       // шлях проходить крізь зону
        }
        if (i > 0) {
            int step = std::abs(path[i].row - path[i - 1].row) + std::abs(path[i].col - path[i - 1].col);
            if (step != 1) {
                return false;                   // «стрибок» більше ніж на одну клітинку
            }
        }
    }
    return true;
}

int main()
{
    // --- Карта ---
    Grid g = make_grid({
        "S...#....",
        ".##.#.##.",
        ".#..#..#.",
        ".#.##.##.",
        "........G",
    });
    check(g.rows == 5 && g.cols == 9, "карта 5 x 9");
    check(g.start == (Cell{0, 0}), "S знайдено в (0, 0)");
    check(g.targets.count('G') == 1 && g.targets['G'] == (Cell{4, 8}), "G знайдено в (4, 8)");
    check(!g.is_free(Cell{0, 4}), "'#' — не вільна");
    check(!g.is_free(Cell{-1, 0}) && !g.is_free(Cell{0, 9}), "за межами карти — не вільна");

    Grid bad;
    std::string error;
    check(!load_grid("немає_такого_файлу.txt", bad, error), "неіснуючий файл -> помилка");

    // --- BFS ---
    std::vector<Cell> path = find_path(g, g.start, g.targets['G']);
    check(path.size() == 13, "шлях S -> G: 12 кроків (13 клітинок)");
    check(!path.empty() && path.front() == g.start && path.back() == g.targets['G'], "шлях починається в S і закінчується в G");
    check(path_is_valid(g, path), "шлях не заходить у зони і йде по сусідніх клітинках");
    check(find_path(g, g.start, g.start).size() == 1, "шлях з S в S — одна клітинка");

    Grid closed = make_grid({
        "S....",
        "..###",
        "..#G#",
        "..###",
    });
    check(find_path(closed, closed.start, closed.targets['G']).empty(), "ціль в оточенні -> шляху немає");

    std::vector<std::vector<int>> dist = distances_from(g, g.start);
    check(dist[4][8] == 12, "distances_from: до G 12 кроків");
    check(dist[0][4] == -1, "distances_from: зона = -1");

    // --- Буфер ---
    Grid open = make_grid({
        "S......",
        ".......",
        "...#...",
        ".......",
        "......G",
    });
    Grid buffered = add_buffer(open, 1);
    check(buffered.cells[1][2] == BUFFER && buffered.cells[3][4] == BUFFER, "буфер навколо зони, з діагоналями");
    check(buffered.cells[0][2] == FREE, "далі ніж 1 клітинка — не буфер");
    check(buffered.cells[2][3] == ZONE, "сама зона лишається '#'");
    std::vector<Cell> safe_path = find_path(buffered, open.start, open.targets['G']);
    check(path_is_valid(buffered, safe_path) && safe_path.size() == 11, "шлях з буфером: 10 кроків, буфер обійдено");

    // --- Точки повороту ---
    std::vector<Cell> line = {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 2}, {2, 3}};
    std::vector<Cell> turns = keep_turns(line);
    check(turns.size() == 4, "keep_turns: старт, 2 повороти, фініш");
    check(turns.size() == 4 && turns[1] == (Cell{0, 2}) && turns[2] == (Cell{2, 2}), "keep_turns: повороти в (0,2) і (2,2)");
    check(path_length_m(g, line) == path_length_m(g, turns), "довжина після keep_turns не змінилась");

    // --- Метри і GPS ---
    Offset o = cell_offset(g, Cell{0, 3});
    check(o.north_m == 0 && o.east_m == 30, "3 клітинки на схід = 30 м схід");
    o = cell_offset(g, Cell{4, 0});
    check(o.north_m == -40 && o.east_m == 0, "4 рядки вниз = 40 м на ПІВДЕНЬ (north = -40)");

    GeoPoint home{50.4501, 30.5234};   // Київ
    GeoPoint p = offset_to_geo(home, Offset{300, 400});
    check(std::fabs(distance_m(home, p) - 500.0) < 1.0, "300 м північ + 400 м схід = 500 м");
    check(geo_to_cell(g, home, offset_to_geo(home, cell_offset(g, Cell{4, 8}))) == (Cell{4, 8}),
          "клітинка -> GPS -> клітинка повертає ту саму клітинку");

    std::cout << "\n" << (g_failed == 0 ? "Усе працює!" : "Є помилки: " + std::to_string(g_failed)) << "\n";
    return g_failed == 0 ? 0 : 1;
}
