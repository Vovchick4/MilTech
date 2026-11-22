// Готові функції польоту (урок 4). Ти вже писав такі в ardupilot-novachky, уроки 6–8.
// Нове тут — «вартовий» FlightGuard, який у польоті перевіряє, чи дрон не в зоні.
#pragma once

#include <vector>

#include <mavsdk/plugins/action/action.hpp>
#include <mavsdk/plugins/telemetry/telemetry.hpp>

#include "grid.hpp"
#include "route.hpp"

void wait_seconds(int seconds);

// Поточна позиція дрона як GeoPoint.
GeoPoint current_position(mavsdk::Telemetry& telemetry);

// ARM + зліт з повторними спробами (поки SITL «прогрівається»). true = злетіли.
bool arm_and_takeoff(mavsdk::Action& action, mavsdk::Telemetry& telemetry, float altitude_m);

// Вартовий: раз на секунду дивиться, в якій клітинці дрон.
// Рахує, скільки разів дрон був у зоні '#', у буфері '+' або взагалі за межами карти.
struct FlightGuard {
    const Grid* original = nullptr;   // карта БЕЗ буфера (справжні зони)
    const Grid* buffered = nullptr;   // карта З буфером
    GeoPoint home{0, 0};
    int zone_seconds = 0;
    int buffer_seconds = 0;
    int outside_seconds = 0;

    void check(GeoPoint now);
    void print_report() const;
};

// Летіти в точку і чекати, поки долетимо (ближче ARRIVED_RADIUS_M).
// Повертає false, якщо мотори вимкнулись у дорозі.
bool fly_to(mavsdk::Action& action, mavsdk::Telemetry& telemetry, GeoPoint target, float altitude_amsl,
            FlightGuard& guard);

// Пролетіти по точках маршруту (перша точка — там, де дрон уже є, її пропускаємо).
bool fly_route(mavsdk::Action& action, mavsdk::Telemetry& telemetry, const Grid& grid, GeoPoint home,
               float altitude_amsl, const std::vector<Cell>& points, FlightGuard& guard);

// Посадка тут і очікування, поки мотори вимкнуться.
void land_and_wait(mavsdk::Action& action, mavsdk::Telemetry& telemetry);
