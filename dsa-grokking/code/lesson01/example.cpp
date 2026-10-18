// Урок 1. Бінарний пошук: як знайти слово в словнику, не гортаючи всі сторінки.
//   g++ -std=c++17 -Wall example.cpp -o example && ./example

#include <iostream>
#include <vector>

// Лінійний пошук: гортаємо словник з першої сторінки. Повертає номер або -1.
// Рахуємо кроки, щоб порівняти.
int linear_search(const std::vector<int>& items, int target, int& steps)
{
    steps = 0;
    for (int i = 0; i < (int)items.size(); i++) {
        steps = steps + 1;
        if (items[i] == target) {
            return i;
        }
    }
    return -1;
}

// Бінарний пошук: відкриваємо словник посередині і вирішуємо, в якій половині шукати далі.
// Працює ТІЛЬКИ для відсортованого списку.
int binary_search(const std::vector<int>& items, int target, int& steps)
{
    steps = 0;
    int low = 0;
    int high = (int)items.size() - 1;

    while (low <= high) {
        steps = steps + 1;
        int mid = low + (high - low) / 2;   // середина діапазону
        int guess = items[mid];

        if (guess == target) {
            return mid;                      // вгадали
        }
        if (guess < target) {
            low = mid + 1;                   // надто мало — відкидаємо ліву половину
        } else {
            high = mid - 1;                  // надто багато — відкидаємо праву половину
        }
    }
    return -1;                               // low «перестрибнув» high — елемента немає
}

int main()
{
    // Журнал польоту: секунди, коли дрон проходив точки маршруту (вже за зростанням)
    std::vector<int> times = {0, 12, 25, 31, 47, 58, 66, 80, 95, 120};
    int steps = 0;

    std::cout << "Шукаємо момент 66 с серед 10 записів\n";
    int i = binary_search(times, 66, steps);
    std::cout << "  бінарний пошук: індекс " << i << ", кроків " << steps << "\n";
    i = linear_search(times, 66, steps);
    std::cout << "  лінійний пошук: індекс " << i << ", кроків " << steps << "\n";

    std::cout << "\nШукаємо 50 с (такого запису немає)\n";
    i = binary_search(times, 50, steps);
    std::cout << "  бінарний пошук: " << i << " за " << steps << " кроки\n";

    // А тепер журнал на мільйон записів
    std::vector<int> big;
    for (int k = 0; k < 1000000; k++) {
        big.push_back(k * 3);
    }
    std::cout << "\nЖурнал на 1 000 000 записів, шукаємо останній:\n";
    binary_search(big, big.back(), steps);
    std::cout << "  бінарний пошук: " << steps << " кроків\n";
    linear_search(big, big.back(), steps);
    std::cout << "  лінійний пошук: " << steps << " кроків\n";

    std::cout << "\n   n      | лінійний (n) | бінарний (log n)\n";
    int sizes[] = {100, 1000, 1000000, 1000000000};
    for (int k = 0; k < 4; k++) {
        int n = sizes[k];
        int log_steps = 0;
        int x = n;
        while (x > 1) { x = x / 2; log_steps = log_steps + 1; }
        std::cout.width(10); std::cout << n << " | ";
        std::cout.width(12); std::cout << n << " | ";
        std::cout << log_steps + 1 << "\n";
    }
    return 0;
}
