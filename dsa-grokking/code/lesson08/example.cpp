// Урок 8. Жадібні алгоритми: на кожному кроці беремо найкраще зараз.
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <vector>

// ---- Задача 1. Польотні вікна ----
// Є заявки на використання одного дрона: [початок, кінець) у хвилинах.
// Хочемо виконати якомога БІЛЬШЕ заявок. Жадібно: завжди беремо ту, що закінчується РАНІШЕ.
struct Window {
    std::string name;
    int start;
    int end;
};

bool ends_earlier(const Window& a, const Window& b) { return a.end < b.end; }

std::vector<Window> schedule(std::vector<Window> windows)
{
    std::sort(windows.begin(), windows.end(), ends_earlier);
    std::vector<Window> chosen;
    int busy_until = 0;
    for (int i = 0; i < (int)windows.size(); i++) {
        if (windows[i].start >= busy_until) {        // не перетинається з уже обраними
            chosen.push_back(windows[i]);
            busy_until = windows[i].end;
            std::cout << "  беремо " << windows[i].name << " [" << windows[i].start << ", " << windows[i].end << ")\n";
        } else {
            std::cout << "  пропускаємо " << windows[i].name << " — дрон зайнятий до " << busy_until << "\n";
        }
    }
    return chosen;
}

// ---- Задача 2. Покриття зон ретрансляторами ----
// Є зони, які треба покрити зв'язком, і місця, де можна поставити ретранслятор (кожне покриває кілька зон).
// Хочемо якомога МЕНШЕ ретрансляторів. Точний розв'язок — перебрати всі комбінації: 2^n варіантів.
// Жадібно: щоразу ставимо той, що покриває найбільше ЩЕ НЕ покритих зон. Не завжди ідеально, але швидко.
struct Station {
    std::string name;
    std::set<std::string> covers;
};

std::vector<std::string> cover_zones(std::set<std::string> zones_left, const std::vector<Station>& stations)
{
    std::vector<std::string> chosen;
    while (!zones_left.empty()) {
        int best = -1;
        int best_new = 0;
        for (int i = 0; i < (int)stations.size(); i++) {
            int new_zones = 0;
            for (const std::string& z : stations[i].covers) {
                if (zones_left.count(z)) new_zones = new_zones + 1;
            }
            if (new_zones > best_new) {
                best_new = new_zones;
                best = i;
            }
        }
        if (best == -1) {
            std::cout << "  решту зон покрити нічим!\n";
            break;
        }
        chosen.push_back(stations[best].name);
        std::cout << "  ставимо " << stations[best].name << " — нових зон: " << best_new << "\n";
        for (const std::string& z : stations[best].covers) zones_left.erase(z);
    }
    return chosen;
}

int main()
{
    std::cout << "Задача 1. Польотні вікна (беремо ту заявку, що закінчується раніше):\n";
    std::vector<Window> w = {{"Розвідка", 9, 11}, {"Доставка", 10, 12}, {"Патруль", 11, 13}, {"Зйомка", 13, 14}, {"Тест", 8, 15}};
    std::vector<Window> ok = schedule(w);
    std::cout << "Виконано заявок: " << ok.size() << "\n";

    std::cout << "\nЗадача 2. Покриття зон (щоразу — станцію з найбільшою кількістю нових зон):\n";
    std::set<std::string> zones = {"Північ", "Південь", "Схід", "Захід", "Центр", "Ліс", "Річка"};
    std::vector<Station> st = {
        {"Вишка-A", {"Північ", "Центр", "Ліс"}},
        {"Вишка-B", {"Південь", "Центр", "Річка"}},
        {"Вишка-C", {"Схід", "Захід"}},
        {"Вишка-D", {"Ліс", "Річка"}},
        {"Вишка-E", {"Захід", "Південь"}},
    };
    std::vector<std::string> chosen = cover_zones(zones, st);
    std::cout << "Станцій: " << chosen.size() << "\n";

    std::cout << "\nЖадібний алгоритм не завжди дає ідеальну відповідь, але дає ХОРОШУ і швидко.\n"
                 "Для 30 станцій повний перебір — мільярд варіантів; жадібний — секунда.\n";
    return 0;
}
