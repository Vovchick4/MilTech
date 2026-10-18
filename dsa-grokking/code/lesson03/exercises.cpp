// Урок 3. Вправи. Заповни TODO. Усі розв'язки — РЕКУРСИВНІ (без циклів for/while).
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include "../common/check.hpp"

// 3.1 Сума чисел від 1 до n рекурсивно. sum_to(4) = 1+2+3+4 = 10. sum_to(0) = 0.
int sum_to(int n)
{
    // TODO: база n == 0; рекурсія n + sum_to(n - 1)
    (void)n;
    return 0;
}

// 3.2 Кількість елементів у векторі, починаючи з індексу from, рекурсивно (без size() у відповіді напряму).
// count_from(v, 0) має дорівнювати v.size().
int count_from(const std::vector<int>& v, int from)
{
    // TODO: база — from дійшов до кінця; рекурсія — 1 + count_from(v, from + 1)
    (void)v;
    (void)from;
    return 0;
}

// 3.3 Максимум у векторі рекурсивно. Вектор не порожній.
// Ідея: максимум = більше з (перший елемент, максимум решти).
int max_from(const std::vector<int>& v, int from)
{
    // TODO: база — лишився один елемент
    (void)v;
    (void)from;
    return 0;
}

// 3.4 Бінарний пошук РЕКУРСИВНО: шукаємо target у v[low..high]. Повернути індекс або -1.
int binary_search_rec(const std::vector<int>& v, int target, int low, int high)
{
    // TODO: база low > high -> -1; порівняти v[mid] і піти в ліву або праву половину
    (void)v;
    (void)target;
    (void)low;
    (void)high;
    return -1;
}

// 3.5 (★) Числа Фібоначчі: fib(0)=0, fib(1)=1, fib(n)=fib(n-1)+fib(n-2).
// fib(10) = 55. Після цього поясни (усно), чому fib(40) рахується кілька секунд. (Відповідь — в уроці 9.)
long long fib(int n)
{
    // TODO
    (void)n;
    return 0;
}

int main()
{
    check(sum_to(4) == 10, "3.1 sum_to(4)");
    check(sum_to(0) == 0, "3.1 sum_to(0)");
    check(sum_to(100) == 5050, "3.1 sum_to(100)");

    std::vector<int> v = {5, 1, 9, 3};
    check(count_from(v, 0) == 4, "3.2 count_from");
    check(count_from(v, 4) == 0, "3.2 count_from з кінця");

    check(max_from(v, 0) == 9, "3.3 max_from");
    check(max_from({-5, -2, -9}, 0) == -2, "3.3 max_from від'ємні");

    std::vector<int> s = {2, 5, 8, 12, 16, 23};
    check(binary_search_rec(s, 12, 0, 5) == 3, "3.4 знайти 12");
    check(binary_search_rec(s, 2, 0, 5) == 0, "3.4 знайти перший");
    check(binary_search_rec(s, 7, 0, 5) == -1, "3.4 немає 7");

    check(fib(0) == 0 && fib(1) == 1, "3.5 fib(0), fib(1)");
    check(fib(10) == 55, "3.5 fib(10)");
    check(fib(20) == 6765, "3.5 fib(20)");
    return finish();
}
