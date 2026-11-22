#include "route.hpp"

#include <cmath>
#include <fstream>
#include <iomanip>

const double PI = 3.14159265358979323846;
const double METERS_PER_DEGREE = 111320.0;   // скільки метрів в 1 градусі широти

std::vector<Cell> keep_turns(const std::vector<Cell>& path)
{
    if (path.size() <= 2) {
        return path;
    }
    std::vector<Cell> result;
    result.push_back(path.front());
    for (size_t i = 1; i + 1 < path.size(); i++) {
        // Напрямок «звідки прийшли» і «куди йдемо далі».
        int in_r = path[i].row - path[i - 1].row;
        int in_c = path[i].col - path[i - 1].col;
        int out_r = path[i + 1].row - path[i].row;
        int out_c = path[i + 1].col - path[i].col;
        if (in_r != out_r || in_c != out_c) {
            result.push_back(path[i]);           // напрямок змінився — це поворот
        }
    }
    result.push_back(path.back());
    return result;
}

Offset cell_offset(const Grid& grid, Cell cell)
{
    // Рядки рахуються ВНИЗ (на південь), тому північ = S.row - row.
    return Offset{(grid.start.row - cell.row) * grid.cell_m, (cell.col - grid.start.col) * grid.cell_m};
}

GeoPoint offset_to_geo(GeoPoint home, Offset offset)
{
    double lat = home.lat + offset.north_m / METERS_PER_DEGREE;
    // Градус довготи коротшає ближче до полюсів, тому ділимо ще на cos(широти).
    double lon = home.lon + offset.east_m / (METERS_PER_DEGREE * std::cos(home.lat * PI / 180.0));
    return GeoPoint{lat, lon};
}

double distance_m(GeoPoint a, GeoPoint b)
{
    double north = (b.lat - a.lat) * METERS_PER_DEGREE;
    double east = (b.lon - a.lon) * METERS_PER_DEGREE * std::cos(a.lat * PI / 180.0);
    return std::sqrt(north * north + east * east);
}

Cell geo_to_cell(const Grid& grid, GeoPoint home, GeoPoint point)
{
    double north = (point.lat - home.lat) * METERS_PER_DEGREE;
    double east = (point.lon - home.lon) * METERS_PER_DEGREE * std::cos(home.lat * PI / 180.0);
    int row = grid.start.row - static_cast<int>(std::lround(north / grid.cell_m));
    int col = grid.start.col + static_cast<int>(std::lround(east / grid.cell_m));
    return Cell{row, col};
}

double path_length_m(const Grid& grid, const std::vector<Cell>& points)
{
    double total = 0.0;
    for (size_t i = 1; i < points.size(); i++) {
        Offset a = cell_offset(grid, points[i - 1]);
        Offset b = cell_offset(grid, points[i]);
        total += std::hypot(b.north_m - a.north_m, b.east_m - a.east_m);
    }
    return total;
}

bool write_waypoints_file(const std::string& path, const Grid& grid, GeoPoint home, float altitude_m,
                          const std::vector<Cell>& points)
{
    std::ofstream file(path);
    if (!file) {
        return false;
    }
    // Колонки: номер, поточна, система координат, команда, 4 параметри, lat, lon, висота, автопродовження.
    // Рядок 0 — дім. Далі точки: команда 16 = NAV_WAYPOINT, система 3 = висота над домом.
    file << "QGC WPL 110\n";
    file << std::fixed << std::setprecision(7);
    file << "0\t1\t0\t16\t0\t0\t0\t0\t" << home.lat << "\t" << home.lon << "\t0\t1\n";
    int index = 1;
    for (const Cell& cell : points) {
        GeoPoint p = offset_to_geo(home, cell_offset(grid, cell));
        file << index << "\t0\t3\t16\t0\t0\t0\t0\t" << p.lat << "\t" << p.lon << "\t" << std::setprecision(1)
             << altitude_m << std::setprecision(7) << "\t1\n";
        index++;
    }
    return static_cast<bool>(file);
}
