#include "flight.hpp"

#include <chrono>
#include <cmath>
#include <iostream>
#include <thread>

using namespace mavsdk;

const double ARRIVED_RADIUS_M = 4.0;   // ближче — вважаємо, що долетіли

void wait_seconds(int seconds)
{
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}

GeoPoint current_position(Telemetry& telemetry)
{
    Telemetry::Position p = telemetry.position();
    return GeoPoint{p.latitude_deg, p.longitude_deg};
}

bool arm_and_takeoff(Action& action, Telemetry& telemetry, float altitude_m)
{
    action.set_takeoff_altitude(altitude_m);
    bool started = false;
    for (int attempt = 1; attempt <= 20; attempt++) {
        Action::Result arm_result = action.arm();
        if (arm_result == Action::Result::Success) {
            Action::Result takeoff_result = action.takeoff();
            if (takeoff_result == Action::Result::Success) {
                started = true;
                break;
            }
            std::cout << "  зліт поки не вдається (" << takeoff_result << "), спроба " << attempt << "\n";
        } else {
            std::cout << "  ARM поки не вдається (" << arm_result << "), спроба " << attempt << "\n";
        }
        wait_seconds(3);
    }
    if (!started) {
        std::cout << "Не вдалося злетіти. Причина — у Mission Planner / QGC -> Messages\n";
        return false;
    }
    while (telemetry.position().relative_altitude_m < altitude_m - 0.5f) {
        if (!telemetry.armed()) {
            std::cout << "Мотори вимкнулись під час зльоту!\n";
            return false;
        }
        wait_seconds(1);
    }
    std::cout << "Злетіли на " << telemetry.position().relative_altitude_m << " м\n";
    return true;
}

void FlightGuard::check(GeoPoint now)
{
    Cell cell = geo_to_cell(*original, home, now);
    if (!original->in_bounds(cell)) {
        outside_seconds++;
        std::cout << "  !!! ВАРТОВИЙ: дрон ЗА МЕЖАМИ КАРТИ (клітинка " << cell.row << ", " << cell.col << ")\n";
    } else if (original->cells[cell.row][cell.col] == ZONE) {
        zone_seconds++;
        std::cout << "  !!! ВАРТОВИЙ: дрон У ЗАБОРОНЕНІЙ ЗОНІ (клітинка " << cell.row << ", " << cell.col << ")\n";
    } else if (!buffered->is_free(cell)) {
        buffer_seconds++;
        std::cout << "  ВАРТОВИЙ: дрон у буфері біля зони (клітинка " << cell.row << ", " << cell.col << ")\n";
    }
}

void FlightGuard::print_report() const
{
    std::cout << "Звіт вартового: у зоні " << zone_seconds << " с, у буфері " << buffer_seconds
              << " с, за межами карти " << outside_seconds << " с";
    if (zone_seconds == 0 && outside_seconds == 0) {
        std::cout << "  -> ПОЛІТ ЧИСТИЙ\n";
    } else {
        std::cout << "  -> Є ПОРУШЕННЯ!\n";
    }
}

bool fly_to(Action& action, Telemetry& telemetry, GeoPoint target, float altitude_amsl, FlightGuard& guard)
{
    // NAN замість курсу = «дивись куди хочеш».
    Action::Result result = action.goto_location(target.lat, target.lon, altitude_amsl, NAN);
    if (result != Action::Result::Success) {
        std::cout << "  GOTO: " << result << "\n";
        return false;
    }
    while (true) {
        if (!telemetry.armed()) {
            std::cout << "  Мотори вимкнулись у дорозі!\n";
            return false;
        }
        GeoPoint now = current_position(telemetry);
        guard.check(now);
        double left = distance_m(now, target);
        std::cout << "    до точки " << static_cast<int>(left) << " м\n";
        if (left < ARRIVED_RADIUS_M) {
            return true;
        }
        wait_seconds(1);
    }
}

bool fly_route(Action& action, Telemetry& telemetry, const Grid& grid, GeoPoint home, float altitude_amsl,
               const std::vector<Cell>& points, FlightGuard& guard)
{
    for (size_t i = 1; i < points.size(); i++) {
        Offset o = cell_offset(grid, points[i]);
        std::cout << "  -> точка " << i << "/" << points.size() - 1 << ": клітинка (" << points[i].row << ", "
                  << points[i].col << "), " << o.north_m << " м північ, " << o.east_m << " м схід\n";
        if (!fly_to(action, telemetry, offset_to_geo(home, o), altitude_amsl, guard)) {
            return false;
        }
    }
    return true;
}

void land_and_wait(Action& action, Telemetry& telemetry)
{
    std::cout << "LAND: " << action.land() << "\n";
    while (telemetry.armed()) {
        wait_seconds(1);
    }
    std::cout << "Сіли, мотори вимкнено.\n";
}
