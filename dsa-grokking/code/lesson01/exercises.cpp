// Урок 1. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include "../common/check.hpp"

// 1.1 Бінарний пошук — напиши сам, не підглядаючи в example.cpp.
// Повернути індекс target у відсортованому items або -1.
int binary_search(const std::vector<int>& items, int target)
{
    // TODO
    (void)items;
    (void)target;
    return -1;
}

// 1.2 Скільки максимум кроків зробить бінарний пошук у списку з n елементів?
// Це кількість разів, яку n можна ділити на 2, поки не стане 0:  8 -> 4 -> 2 -> 1 -> 0 = 4 кроки.
int max_steps(int n)
{
    // TODO
    (void)n;
    return 0;
}

// 1.3 Для кожного алгоритму вибери складність. Заміни "?" на один з рядків:
//     "O(1)", "O(log n)", "O(n)", "O(n log n)", "O(n^2)"
std::string c_a = "?";  // взяти останній елемент масиву
std::string c_b = "?";  // надрукувати всі елементи масиву
std::string c_c = "?";  // бінарний пошук у відсортованому масиві
std::string c_d = "?";  // порівняти кожен дрон з кожним іншим (чи не надто близько)
std::string c_e = "?";  // відсортувати масив швидким сортуванням (урок 4)

// 1.4 (★) Знайти ПЕРШИЙ запис, час якого >= t (а не рівний!). Якщо всі менші — повернути items.size().
// {0, 12, 25, 31}: t=20 -> 2, t=25 -> 2, t=99 -> 4.
// Підказка: якщо items[mid] >= t, відповідь — mid або лівіше (high = mid); інакше — правіше (low = mid + 1).
// Цикл while (low < high), high починається з items.size().
int first_at_least(const std::vector<int>& items, int t)
{
    // TODO
    (void)items;
    (void)t;
    return 0;
}

int main()
{
    std::vector<int> v = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    check(binary_search(v, 23) == 5, "1.1 знайти 23");
    check(binary_search(v, 2) == 0, "1.1 знайти перший");
    check(binary_search(v, 91) == 9, "1.1 знайти останній");
    check(binary_search(v, 7) == -1, "1.1 немає 7");
    check(binary_search({}, 7) == -1, "1.1 порожній список");

    check(max_steps(8) == 4, "1.2 max_steps(8) == 4");
    check(max_steps(100) == 7, "1.2 max_steps(100) == 7");
    check(max_steps(1000000) == 20, "1.2 max_steps(1000000) == 20");

    check(c_a == "O(1)", "1.3 a: останній елемент");
    check(c_b == "O(n)", "1.3 b: надрукувати всі");
    check(c_c == "O(log n)", "1.3 c: бінарний пошук");
    check(c_d == "O(n^2)", "1.3 d: кожен з кожним");
    check(c_e == "O(n log n)", "1.3 e: швидке сортування");

    std::vector<int> t = {0, 12, 25, 31};
    check(first_at_least(t, 20) == 2, "1.4 t=20");
    check(first_at_least(t, 25) == 2, "1.4 t=25");
    check(first_at_least(t, -1) == 0, "1.4 t=-1");
    check(first_at_least(t, 99) == 4, "1.4 t=99");
    return finish();
}
