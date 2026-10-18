// Урок 4. Швидке сортування і принцип «розділяй і володарюй».
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <iostream>
#include <string>
#include <vector>

void print(const std::vector<int>& v)
{
    std::cout << "{";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "}";
}

// Швидке сортування.
// 1. База: список з 0 або 1 елемента вже відсортований.
// 2. Обираємо опорний елемент (pivot).
// 3. Розкладаємо решту на дві купки: менші за опорний і більші.
// 4. Сортуємо кожну купку тим самим способом (рекурсія) і склеюємо: менші + опорний + більші.
std::vector<int> quicksort(const std::vector<int>& v, int depth)
{
    std::string indent(depth * 2, ' ');
    if (v.size() <= 1) {              // база
        return v;
    }
    int pivot = v[0];                 // опорний — перший (у вправах зробимо краще)
    std::vector<int> less, greater;
    for (int i = 1; i < (int)v.size(); i++) {
        if (v[i] <= pivot) less.push_back(v[i]);
        else greater.push_back(v[i]);
    }
    std::cout << indent << "pivot=" << pivot << "  менші "; print(less);
    std::cout << "  більші "; print(greater); std::cout << "\n";

    std::vector<int> result = quicksort(less, depth + 1);
    result.push_back(pivot);
    std::vector<int> right = quicksort(greater, depth + 1);
    for (int i = 0; i < (int)right.size(); i++) result.push_back(right[i]);
    return result;
}

int main()
{
    std::vector<int> heights = {33, 10, 15, 7, 42, 21, 3};
    std::cout << "Висоти точок маршруту: "; print(heights); std::cout << "\n\n";
    std::vector<int> sorted = quicksort(heights, 0);
    std::cout << "\nВідсортовано: "; print(sorted); std::cout << "\n";

    std::cout << "\nЩо буде, якщо список ВЖЕ відсортований, а опорний — завжди перший?\n";
    std::vector<int> bad = {1, 2, 3, 4, 5};
    quicksort(bad, 0);
    std::cout << "Купка «більші» щоразу на 1 коротша: n рівнів по n кроків = O(n^2). Поганий випадок!\n"
                 "Ліки: брати опорний випадково або посередині (вправа 4.3).\n";
    return 0;
}
