// Урок 10. k найближчих сусідів (KNN): «скажи мені, хто твої сусіди, і я скажу, хто ти».
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

// Об'єкт у небі, який бачить радар: дві ознаки — швидкість і розмір.
struct Object {
    std::string label;   // "дрон" або "птах" (для відомих об'єктів)
    double speed;        // м/с
    double size;         // м
};

// Відстань між двома об'єктами у «просторі ознак» — теорема Піфагора.
double distance(const Object& a, const Object& b)
{
    double ds = a.speed - b.speed;
    double dz = a.size - b.size;
    return std::sqrt(ds * ds + dz * dz);
}

// Класифікувати невідомий об'єкт: подивитись на k найближчих відомих і взяти найчастішу мітку.
std::string classify(const std::vector<Object>& known, const Object& unknown, int k)
{
    // пари (відстань, індекс) — відсортуємо за відстанню
    std::vector<std::pair<double, int>> dist;
    for (int i = 0; i < (int)known.size(); i++) {
        dist.push_back({distance(known[i], unknown), i});
    }
    std::sort(dist.begin(), dist.end());

    int drones = 0, birds = 0;
    std::cout << "  найближчі " << k << ":\n";
    for (int j = 0; j < k && j < (int)dist.size(); j++) {
        const Object& n = known[dist[j].second];
        std::cout << "    " << n.label << " (швидкість " << n.speed << ", розмір " << n.size
                  << "), відстань " << dist[j].first << "\n";
        if (n.label == "дрон") drones = drones + 1;
        else birds = birds + 1;
    }
    return drones > birds ? "дрон" : "птах";
}

int main()
{
    // Що ми вже знаємо (навчальні дані)
    std::vector<Object> known = {
        {"дрон", 15, 0.5}, {"дрон", 20, 0.6}, {"дрон", 12, 0.4}, {"дрон", 25, 0.8},
        {"птах", 8, 0.3},  {"птах", 10, 0.2}, {"птах", 6, 0.4},  {"птах", 12, 0.3},
    };

    Object a = {"?", 18, 0.5};
    std::cout << "Об'єкт A: швидкість 18, розмір 0.5\n";
    std::string label_a = classify(known, a, 3);
    std::cout << "  => " << label_a << "\n\n";

    Object b = {"?", 9, 0.3};
    std::cout << "Об'єкт B: швидкість 9, розмір 0.3\n";
    std::string label_b = classify(known, b, 3);
    std::cout << "  => " << label_b << "\n\n";

    std::cout << "Чому k = 3, а не 1? Один сусід може бути «випадковим». Чому не 8? Тоді завжди перемагає\n"
                 "більшість у всіх даних. Зазвичай беруть k ≈ √(кількість відомих об'єктів).\n";
    return 0;
}
