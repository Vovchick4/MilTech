// Урок 9. Динамічне програмування: розбити задачу на підзадачі і запам'ятати відповіді.
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <iostream>
#include <string>
#include <vector>

// ---- 1. Фібоначчі: чому «наївна» рекурсія така повільна ----
long long calls = 0;
long long fib_slow(int n)
{
    calls = calls + 1;
    if (n < 2) return n;
    return fib_slow(n - 1) + fib_slow(n - 2);   // fib(n-2) рахується знову і знову
}

long long fib_fast(int n)
{
    std::vector<long long> memo(n + 2, 0);      // таблиця відповідей
    memo[1] = 1;
    for (int i = 2; i <= n; i++) {
        memo[i] = memo[i - 1] + memo[i - 2];    // кожна підзадача — один раз
    }
    return memo[n];
}

// ---- 2. Рюкзак: що взяти на борт дрона ----
struct Item {
    std::string name;
    int weight;   // грами
    int value;    // «корисність» місії
};

// Доповнити рядок пробілами до width символів (кирилична літера — 2 байти, тому рахуємо символи, а не байти)
std::string pad(const std::string& text, int width)
{
    int chars = 0;
    for (int i = 0; i < (int)text.size(); i++) {
        if (((unsigned char)text[i] & 0xC0) != 0x80) chars = chars + 1;   // не «хвіст» багатобайтового символу
    }
    return text + std::string(std::max(0, width - chars), ' ');
}

int main()
{
    calls = 0;
    std::cout << "fib_slow(30) = " << fib_slow(30) << ", викликів функції: " << calls << "\n";
    std::cout << "fib_fast(30) = " << fib_fast(30) << ", кроків: ~30\n";

    // Дрон підіймає 4000 г. Що взяти, щоб корисність була максимальною?
    std::vector<Item> items = {
        {"Камера", 3000, 10},
        {"Тепловізор", 1000, 3},
        {"Ретранслятор", 2000, 4},
        {"Прожектор", 1000, 2},
    };
    const int CAPACITY = 4000;
    const int STEP = 1000;                         // розглядаємо вагу з кроком 1 кг -> 4 стовпці
    const int COLS = CAPACITY / STEP;

    // grid[i][w] = найкраща корисність, якщо дозволені перші i предметів і ліміт ваги (w+1)*STEP
    std::vector<std::vector<int>> grid(items.size() + 1, std::vector<int>(COLS, 0));

    std::cout << "\nТаблиця рюкзака (рядок — предмети, стовпець — ліміт ваги):\n";
    std::cout << pad("", 17);
    for (int w = 0; w < COLS; w++) std::cout << " " << (w + 1) * STEP << "г";
    std::cout << "\n";

    for (int i = 1; i <= (int)items.size(); i++) {
        const Item& it = items[i - 1];
        std::cout << pad(it.name, 16) << " ";
        for (int w = 0; w < COLS; w++) {
            int limit = (w + 1) * STEP;
            int without = grid[i - 1][w];                        // не брати цей предмет
            int with = 0;
            if (it.weight <= limit) {                             // предмет узагалі влазить?
                int remaining = limit - it.weight;                // скільки місця лишається
                int best_rest = remaining > 0 ? grid[i - 1][remaining / STEP - 1] : 0;
                with = it.value + best_rest;                      // взяти + найкраще з того, що лишилось
            }
            grid[i][w] = std::max(with, without);
            std::cout.width(6); std::cout << grid[i][w];
        }
        std::cout << "\n";
    }
    std::cout << "\nВідповідь (правий нижній кут): " << grid[items.size()][COLS - 1] << "\n";
    std::cout << "Кожна клітинка = max(не брати предмет, взяти предмет + найкраще для ваги, що лишилась).\n";
    return 0;
}
