// Урок 2. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include "../common/check.hpp"

// 2.1 Індекс НАЙБІЛЬШОГО елемента. Масив не порожній.
int find_largest(const std::vector<int>& v)
{
    // TODO
    (void)v;
    return 0;
}

// 2.2 Сортування вибором за СПАДАННЯМ (від більшого до меншого).
// Повернути новий відсортований вектор, не змінюючи вхідний (він і так копія — параметр без &).
std::vector<int> selection_sort_desc(std::vector<int> v)
{
    std::vector<int> sorted;
    // TODO: поки v не порожній — знайти найбільший, перекласти в sorted, прибрати з v (v.erase(v.begin() + i))
    (void)v;
    return sorted;
}

// 2.3 Скільки операцій робить сортування вибором для n елементів?
// Порахуй вкладеними циклами: для кожного з n місць переглядаємо всі елементи, що лишились.
// n = 4: 4 + 3 + 2 + 1 = 10.
int selection_sort_steps(int n)
{
    // TODO
    (void)n;
    return 0;
}

// 2.4 Що швидше? Заміни "?" на "масив" або "список".
std::string q_a = "?";  // прочитати 1000-й елемент
std::string q_b = "?";  // вставити елемент на самий початок
std::string q_c = "?";  // пройти по всіх елементах і порахувати суму (підказка: кеш процесора, урок у README)
std::string q_d = "?";  // видалити елемент з середини, якщо ми ВЖЕ стоїмо на ньому

// 2.5 (★) Прибрати дублікати з ВІДСОРТОВАНОГО масиву: {1, 1, 2, 3, 3, 3} -> {1, 2, 3}. O(n).
// Підказка: дублікати стоять поруч — порівнюй з попереднім.
std::vector<int> unique_sorted(const std::vector<int>& v)
{
    std::vector<int> result;
    // TODO
    (void)v;
    return result;
}

int main()
{
    check(find_largest({3, 9, 1, 7}) == 1, "2.1 find_largest");
    check(find_largest({5}) == 0, "2.1 один елемент");

    check(selection_sort_desc({3, 9, 1, 7}) == std::vector<int>({9, 7, 3, 1}), "2.2 selection_sort_desc");
    check(selection_sort_desc({2, 2, 1}) == std::vector<int>({2, 2, 1}), "2.2 з повторами");
    check(selection_sort_desc({}).empty(), "2.2 порожній");

    check(selection_sort_steps(4) == 10, "2.3 steps(4) == 10");
    check(selection_sort_steps(100) == 5050, "2.3 steps(100) == 5050  (~ n^2 / 2)");

    check(q_a == "масив", "2.4 a");
    check(q_b == "список", "2.4 b");
    check(q_c == "масив", "2.4 c");
    check(q_d == "список", "2.4 d");

    check(unique_sorted({1, 1, 2, 3, 3, 3}) == std::vector<int>({1, 2, 3}), "2.5 unique_sorted");
    check(unique_sorted({7}) == std::vector<int>({7}), "2.5 один");
    check(unique_sorted({}).empty(), "2.5 порожній");
    return finish();
}
