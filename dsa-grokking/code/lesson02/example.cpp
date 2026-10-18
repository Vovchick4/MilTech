// Урок 2. Масиви і списки. Сортування вибором.
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <algorithm>
#include <iostream>
#include <list>
#include <string>
#include <vector>

struct Drone {
    std::string name;
    int battery; // %
};

void print(const std::vector<Drone>& fleet)
{
    for (int i = 0; i < (int)fleet.size(); i++) {
        std::cout << "  " << fleet[i].name << " " << fleet[i].battery << "%\n";
    }
}

// Знайти індекс дрона з НАЙМЕНШИМ зарядом у масиві.
int find_lowest(const std::vector<Drone>& fleet)
{
    int lowest = 0;
    for (int i = 1; i < (int)fleet.size(); i++) {
        if (fleet[i].battery < fleet[lowest].battery) {
            lowest = i;
        }
    }
    return lowest;
}

// Сортування вибором: щоразу забираємо з «купи» дрон з найменшим зарядом
// і кладемо його в кінець нового, відсортованого списку.
std::vector<Drone> selection_sort(std::vector<Drone> fleet)   // копія — вихідний список не зіпсуємо
{
    std::vector<Drone> sorted;
    while (!fleet.empty()) {
        int lowest = find_lowest(fleet);
        sorted.push_back(fleet[lowest]);
        fleet.erase(fleet.begin() + lowest);   // прибрати з «купи»
        std::cout << "  взяли " << sorted.back().name << ", у купі лишилось " << fleet.size() << "\n";
    }
    return sorted;
}

int main()
{
    std::vector<Drone> fleet = {{"Alpha", 76}, {"Bravo", 23}, {"Charlie", 91}, {"Delta", 45}, {"Echo", 60}};
    std::cout << "До сортування:\n";
    print(fleet);

    std::cout << "\nСортування вибором:\n";
    std::vector<Drone> sorted = selection_sort(fleet);
    std::cout << "\nЧерга на зарядку (від найменшого заряду):\n";
    print(sorted);

    // ---- Масив vs список: де що швидко ----
    std::cout << "\nМасив (std::vector) — ряд сидінь у кінотеатрі: усі поруч, номери відомі.\n";
    std::vector<int> arr = {10, 20, 30, 40};
    std::cout << "  arr[2] = " << arr[2] << "   <- миттєво, O(1)\n";

    std::cout << "Список (std::list) — квест з підказками: кожен елемент знає лише, де наступний.\n";
    std::list<int> lst = {10, 20, 30, 40};
    auto it = lst.begin();
    for (int k = 0; k < 2; k++) {
        ++it;                                  // іти по підказках по одному
    }
    std::cout << "  третій елемент списку = " << *it << "   <- треба пройти всі попередні, O(n)\n";
    lst.push_front(5);
    std::cout << "  зате вставити на початок списку — O(1); у масив — зсунути всіх, O(n)\n";
    return 0;
}
