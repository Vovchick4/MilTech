// Урок 5. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include <unordered_map>
#include "../common/check.hpp"

// Готова хеш-функція з example.cpp (для вправи 5.4)
int shelf_for(const std::string& key, int shelves)
{
    int sum = 0;
    for (int i = 0; i < (int)key.size(); i++) {
        sum = sum + (unsigned char)key[i];
    }
    return sum % shelves;
}

// 5.1 Скільки разів зустрічається кожен режим у лозі.
std::unordered_map<std::string, int> count_modes(const std::vector<std::string>& log)
{
    std::unordered_map<std::string, int> result;
    // TODO
    (void)log;
    return result;
}

// 5.2 Прочитати параметр або повернути default_value, якщо його немає.
// НЕ використовуй params[name] (створить ключ; і params тут const). Використай count() і at().
double get_param(const std::unordered_map<std::string, double>& params, const std::string& name, double default_value)
{
    // TODO
    (void)params;
    (void)name;
    return default_value;
}

// 5.3 Чи є в масиві дублікати? Має бути O(n) — з хеш-таблицею, а не «кожен з кожним».
bool has_duplicates(const std::vector<int>& v)
{
    // TODO
    (void)v;
    return false;
}

// 5.4 Домашня хеш-функція з example.cpp: сума кодів літер % shelves.
// Для ключів "ab" і "ba" вона дає ОДНАКОВУ полицю — це називається колізія.
// Повернути кількість ключів зі списку, які потрапили на одну полицю з першим ключем (включно з ним).
int collisions_with_first(const std::vector<std::string>& keys, int shelves)
{
    // TODO: порахуй shelf_for для keys[0] і для кожного ключа; порівняй
    (void)keys;
    (void)shelves;
    return 0;
}

// 5.5 (★) Перший елемент, що повторюється: {3, 5, 3, 5} -> 3; {1, 2, 3} -> -1. O(n).
int first_repeated(const std::vector<int>& v)
{
    // TODO
    (void)v;
    return -1;
}

int main()
{
    std::vector<std::string> log = {"GUIDED", "AUTO", "AUTO", "RTL", "AUTO", "GUIDED"};
    auto m = count_modes(log);
    check(m.size() == 3 && m["AUTO"] == 3 && m["RTL"] == 1, "5.1 count_modes");

    std::unordered_map<std::string, double> p = {{"RTL_ALT", 3000}};
    check(get_param(p, "RTL_ALT", -1) == 3000, "5.2 є параметр");
    check(get_param(p, "XXX", -1) == -1, "5.2 немає -> default");
    check(p.size() == 1, "5.2 таблиця не змінилась");

    check(has_duplicates({3, 1, 4, 1, 5}) == true, "5.3 дублі є");
    check(has_duplicates({3, 1, 4, 5}) == false, "5.3 дублів немає");
    std::vector<int> big(1000000);
    for (int i = 0; i < 1000000; i++) big[i] = i;
    check(has_duplicates(big) == false, "5.3 мільйон елементів (має бути швидко)");

    check(collisions_with_first({"ab", "ba", "cd", "x"}, 1000) == 2, "5.4 ab і ba — колізія");
    check(collisions_with_first({"a", "b"}, 1) == 2, "5.4 одна полиця — всі в колізії");

    check(first_repeated({3, 5, 3, 5}) == 3, "5.5 first_repeated");
    check(first_repeated({1, 2, 3}) == -1, "5.5 без повторів");
    return finish();
}
