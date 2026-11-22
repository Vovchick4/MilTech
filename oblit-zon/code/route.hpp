// Від клітинок до метрів і GPS (урок 3).
#pragma once

#include <string>
#include <vector>

#include "grid.hpp"

// Залишити тільки точки повороту (+ перша і остання).
// 17 клітинок шляху -> 4–6 точок маршруту для дрона.
std::vector<Cell> keep_turns(const std::vector<Cell>& path);

// Зсув клітинки відносно S у метрах. Верх карти = північ, право = схід.
struct Offset {
    double north_m;
    double east_m;
};
Offset cell_offset(const Grid& grid, Cell cell);

struct GeoPoint {
    double lat;
    double lon;
};

// Точка, що на north_m північніше і east_m східніше від home.
GeoPoint offset_to_geo(GeoPoint home, Offset offset);

// Відстань між двома GPS-точками в метрах (для відстаней до кількох км — дуже точно).
double distance_m(GeoPoint a, GeoPoint b);

// У якій клітинці карти зараз дрон (найближча). Може бути поза картою!
Cell geo_to_cell(const Grid& grid, GeoPoint home, GeoPoint point);

// Довжина шляху в метрах (сума відрізків між сусідніми точками).
double path_length_m(const Grid& grid, const std::vector<Cell>& points);

// Записати маршрут у файл формату «QGC WPL 110».
// Його відкривають Mission Planner (Plan -> Load WP File) і QGroundControl (Plan -> Open),
// щоб побачити маршрут на карті ДО польоту.
bool write_waypoints_file(const std::string& path, const Grid& grid, GeoPoint home, float altitude_m,
                          const std::vector<Cell>& points);
