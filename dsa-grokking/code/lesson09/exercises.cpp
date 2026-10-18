// Урок 9. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include <algorithm>
#include "../common/check.hpp"

// 9.1 Фібоначчі з таблицею (без рекурсії). fib(50) має порахуватись миттєво.
long long fib(int n)
{
    // TODO
    (void)n;
    return 0;
}

// 9.2 Сходи. Дрон піднімається «поверхами» по 1 або 2 за крок. Скількома способами
// можна піднятися на n поверхів? ways(1)=1, ways(2)=2, ways(3)=3, ways(4)=5.
// Підказка: на поверх n можна прийти з n-1 або n-2.
long long ways(int n)
{
    // TODO
    (void)n;
    return 0;
}

// 9.3 Рюкзак (0/1): предмети з вагою і цінністю, ліміт ваги capacity. Максимальна цінність.
// Ваги — цілі (грами), таблиця grid[i][w] для w від 0 до capacity.
struct Item {
    int weight;
    int value;
};
int knapsack(const std::vector<Item>& items, int capacity)
{
    // TODO
    (void)items; (void)capacity;
    return 0;
}

// 9.4 (★) Найдовша спільна підпослідовність двох рядків (довжина).
// Для порівняння «схожих» назв команд: lcs("GUIDED", "GUIDE") = 5, lcs("LAND", "LOITER") = 1 ("L"),
// lcs("ARM", "RTL") = 1 ("R").
// Таблиця cell[i][j]: якщо a[i-1]==b[j-1] -> cell[i-1][j-1]+1, інакше max(cell[i-1][j], cell[i][j-1]).
int lcs(const std::string& a, const std::string& b)
{
    // TODO
    (void)a; (void)b;
    return 0;
}

int main()
{
    check(fib(10) == 55, "9.1 fib(10)");
    check(fib(50) == 12586269025LL, "9.1 fib(50) — миттєво");

    check(ways(1) == 1 && ways(2) == 2 && ways(3) == 3 && ways(4) == 5, "9.2 ways 1..4");
    check(ways(30) == 1346269, "9.2 ways(30)");

    std::vector<Item> items = {{3000, 10}, {1000, 3}, {2000, 4}, {1000, 2}};
    check(knapsack(items, 4000) == 13, "9.3 рюкзак 4 кг = 13 (камера + тепловізор)");
    check(knapsack(items, 7000) == 19, "9.3 рюкзак 7 кг = все, 19");
    check(knapsack(items, 500) == 0, "9.3 нічого не влазить");
    check(knapsack({{1, 1}, {1, 1}, {1, 1}}, 2) == 2, "9.3 два з трьох однакових");

    check(lcs("GUIDED", "GUIDE") == 5, "9.4 lcs GUIDED/GUIDE");
    check(lcs("LAND", "LOITER") == 1, "9.4 lcs LAND/LOITER");
    check(lcs("ARM", "RTL") == 1, "9.4 lcs ARM/RTL");
    check(lcs("", "ABC") == 0, "9.4 порожній рядок");
    return finish();
}
