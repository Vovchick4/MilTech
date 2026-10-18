// Урок 4. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include <algorithm>
#include "../common/check.hpp"

// 4.1 «Розділяй і володарюй» без сортування: сума вектора рекурсивно, ділячи його НАВПІЛ.
// sum(v) = sum(ліва половина) + sum(права половина). База: 0 елементів -> 0, 1 елемент -> він сам.
int sum_divide(const std::vector<int>& v, int from, int to)   // діапазон [from, to)
{
    // TODO
    (void)v;
    (void)from;
    (void)to;
    return 0;
}

// 4.2 Швидке сортування, як в example.cpp (без друку).
std::vector<int> quicksort(const std::vector<int>& v)
{
    // TODO
    return v;
}

// 4.3 (★) Швидке сортування з опорним елементом ПОСЕРЕДИНІ (v[v.size() / 2]).
// Увага: опорний треба пропустити при розкладанні, а не v[0]!
std::vector<int> quicksort_mid(const std::vector<int>& v)
{
    // TODO
    return v;
}

// 4.4 Скільки РІВНІВ рекурсії буде у швидкого сортування n елементів у найкращому випадку
// (опорний щоразу ділить навпіл)? Це те саме, що log2(n) із заокругленням угору:
// 8 -> 3, 7 -> 3, 1000 -> 10, 1 -> 0.
int best_case_levels(int n)
{
    // TODO: рахуй, скільки разів треба подвоїти 1, щоб отримати >= n
    (void)n;
    return 0;
}

int main()
{
    std::vector<int> v = {4, 7, 2, 9, 1};
    check(sum_divide(v, 0, 5) == 23, "4.1 sum_divide");
    check(sum_divide(v, 0, 0) == 0, "4.1 порожній діапазон");

    check(quicksort({33, 10, 15, 7, 42, 21, 3}) == std::vector<int>({3, 7, 10, 15, 21, 33, 42}), "4.2 quicksort");
    check(quicksort({5, 5, 1, 5}) == std::vector<int>({1, 5, 5, 5}), "4.2 з повторами");
    check(quicksort({}).empty(), "4.2 порожній");

    check(quicksort_mid({33, 10, 15, 7, 42, 21, 3}) == std::vector<int>({3, 7, 10, 15, 21, 33, 42}), "4.3 quicksort_mid");
    std::vector<int> sorted_in(2000);
    for (int i = 0; i < 2000; i++) sorted_in[i] = i;
    check(quicksort_mid(sorted_in) == sorted_in, "4.3 вже відсортовані 2000 елементів");

    check(best_case_levels(8) == 3, "4.4 levels(8)");
    check(best_case_levels(7) == 3, "4.4 levels(7)");
    check(best_case_levels(1000) == 10, "4.4 levels(1000)");
    check(best_case_levels(1) == 0, "4.4 levels(1)");
    return finish();
}
