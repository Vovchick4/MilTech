// Урок 8. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include <algorithm>
#include <set>
#include "../common/check.hpp"

struct Window {
    int start;
    int end;
};

// 8.1 Максимальна кількість заявок, що не перетинаються (жадібно: сортуємо за кінцем).
int max_windows(std::vector<Window> w)
{
    // TODO
    (void)w;
    return 0;
}

// 8.2 Решта — жадібно. Банкомат видає суму купюрами 500, 200, 100, 50, 20, 10 — якомога МЕНШЕ купюр.
// Повернути кількість купюр. 880 -> 500+200+100+50+20+10 = 6 купюр. Сума завжди кратна 10.
int min_banknotes(int amount)
{
    // TODO: від найбільшої купюри до найменшої — скільки влізе
    (void)amount;
    return 0;
}

// 8.3 Заправка дрона. Маршрут довжиною total_km, зарядки на відстанях stations (відсортовані),
// на одному заряді — range_km. Старт із повним зарядом з точки 0.
// Мінімальна кількість зупинок на зарядку, або -1, якщо долетіти неможливо.
// Жадібно: летимо якомога далі і заряджаємось на ОСТАННІЙ досяжній станції.
int min_charges(int total_km, int range_km, const std::vector<int>& stations)
{
    // TODO
    (void)total_km; (void)range_km; (void)stations;
    return -1;
}

// 8.4 (★) Покриття зон з example.cpp — повернути КІЛЬКІСТЬ обраних станцій, або -1, якщо покрити все неможливо.
struct Station {
    std::set<std::string> covers;
};
int greedy_cover(std::set<std::string> zones, const std::vector<Station>& stations)
{
    // TODO
    (void)zones; (void)stations;
    return -1;
}

int main()
{
    check(max_windows({{9, 11}, {10, 12}, {11, 13}, {13, 14}, {8, 15}}) == 3, "8.1 три вікна");
    check(max_windows({{1, 2}, {2, 3}, {3, 4}}) == 3, "8.1 стик у стик — можна");
    check(max_windows({}) == 0, "8.1 порожньо");

    check(min_banknotes(880) == 6, "8.2 880 -> 6 купюр");
    check(min_banknotes(1000) == 2, "8.2 1000 -> 2");
    check(min_banknotes(30) == 2, "8.2 30 -> 20 + 10");

    check(min_charges(100, 40, {10, 30, 50, 70, 90}) == 2, "8.3 дві зарядки (30, 70)");
    check(min_charges(100, 100, {50}) == 0, "8.3 без зарядок");
    check(min_charges(100, 30, {10, 50, 90}) == -1, "8.3 розрив 40 км — не долетіти");
    check(min_charges(100, 30, {25, 50, 75}) == 3, "8.3 три зарядки");

    std::vector<Station> st = {{{"N", "C", "L"}}, {{"S", "C", "R"}}, {{"E", "W"}}, {{"L", "R"}}, {{"W", "S"}}};
    check(greedy_cover({"N", "S", "E", "W", "C", "L", "R"}, st) == 3, "8.4 три станції");
    check(greedy_cover({"N", "X"}, st) == -1, "8.4 зону X не покрити");
    return finish();
}
