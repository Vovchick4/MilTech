// Урок 5. Хеш-таблиці: пошук за ключем «миттєво».
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

// Домашня хеш-функція: ім'я параметра -> номер «полиці» від 0 до shelves-1.
// Сума кодів літер, остача від ділення на кількість полиць.
int shelf_for(const std::string& key, int shelves)
{
    int sum = 0;
    for (int i = 0; i < (int)key.size(); i++) {
        sum = sum + (unsigned char)key[i];
    }
    return sum % shelves;
}

int main()
{
    // ---- 1. Як хеш-функція розкладає ключі по полицях ----
    std::vector<std::string> names = {"RTL_ALT", "WPNAV_SPEED", "BATT_CAPACITY", "FENCE_ENABLE", "SCR_ENABLE"};
    const int SHELVES = 8;
    std::cout << "Хеш-функція: " << SHELVES << " полиць\n";
    for (int i = 0; i < (int)names.size(); i++) {
        std::cout << "  " << names[i] << " -> полиця " << shelf_for(names[i], SHELVES) << "\n";
    }
    std::cout << "Коли треба знайти RTL_ALT — ідемо одразу на полицю "
              << shelf_for("RTL_ALT", SHELVES) << ", нічого не перебираючи.\n";

    // ---- 2. Готова хеш-таблиця: std::unordered_map ----
    std::unordered_map<std::string, double> params;
    params["RTL_ALT"] = 1500;        // додати
    params["WPNAV_SPEED"] = 1000;
    params["RTL_ALT"] = 3000;        // ключ є -> значення замінюється (ключі не дублюються)

    std::cout << "\nRTL_ALT = " << params["RTL_ALT"] << "\n";
    std::cout << "Чи є FENCE_ENABLE? " << (params.count("FENCE_ENABLE") ? "так" : "ні") << "\n";

    // Пастка: [] для неіснуючого ключа СТВОРЮЄ його
    std::cout << "Розмір до помилки: " << params.size();
    double oops = params["RTL_ATL"];  // одруківка!
    std::cout << ", після params[\"RTL_ATL\"]: " << params.size() << " (значення " << oops << ")\n";
    params.erase("RTL_ATL");

    // ---- 3. Підрахунок: скільки разів дрон побував у кожному режимі ----
    std::vector<std::string> log = {"STABILIZE", "GUIDED", "GUIDED", "AUTO", "AUTO", "AUTO", "RTL", "LAND"};
    std::unordered_map<std::string, int> seconds;
    for (int i = 0; i < (int)log.size(); i++) {
        seconds[log[i]] = seconds[log[i]] + 1;   // тут [] якраз зручно: новий ключ отримує 0, і ми додаємо 1
    }
    std::cout << "\nСекунд у режимах:\n";
    for (const auto& item : seconds) {
        std::cout << "  " << item.first << ": " << item.second << "\n";
    }

    // ---- 4. Дублікати: чи вже бачили цей пакет телеметрії? ----
    std::unordered_map<int, bool> seen;
    std::vector<int> packet_ids = {101, 102, 103, 102, 104, 101};
    std::cout << "\nПакети: ";
    for (int i = 0; i < (int)packet_ids.size(); i++) {
        int id = packet_ids[i];
        if (seen.count(id)) {
            std::cout << id << "(дубль!) ";
        } else {
            seen[id] = true;
            std::cout << id << " ";
        }
    }
    std::cout << "\n";
    return 0;
}
