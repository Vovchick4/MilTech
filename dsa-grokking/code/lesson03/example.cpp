// Урок 3. Рекурсія: функція, яка викликає саму себе.
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <iostream>
#include <string>
#include <vector>

// Зворотний відлік перед зльотом: 3, 2, 1, Пуск!
void countdown(int n)
{
    if (n == 0) {                 // БАЗОВИЙ ВИПАДОК: коли зупинитись
        std::cout << "Пуск!\n";
        return;
    }
    std::cout << n << "... ";
    countdown(n - 1);             // РЕКУРСИВНИЙ ВИПАДОК: та сама задача, але менша
}

// Сума масиву рекурсивно: сума = перший елемент + сума решти.
// depth — лише щоб показати «стопку» викликів відступами.
int sum(const std::vector<int>& v, int from, int depth)
{
    std::string indent(depth * 2, ' ');
    if (from == (int)v.size()) {                       // база: решти немає — сума 0
        std::cout << indent << "sum(порожньо) = 0\n";
        return 0;
    }
    std::cout << indent << "sum від індексу " << from << ": беремо " << v[from] << " і йдемо глибше\n";
    int rest = sum(v, from + 1, depth + 1);           // стек росте
    std::cout << indent << "повернулись: " << v[from] << " + " << rest << " = " << v[from] + rest << "\n";
    return v[from] + rest;                             // стек зменшується
}

// Факторіал: 5! = 5 * 4 * 3 * 2 * 1
long long factorial(int n)
{
    if (n <= 1) return 1;          // база
    return n * factorial(n - 1);   // рекурсія
}

int main()
{
    countdown(3);

    std::cout << "\nСума {4, 7, 2} рекурсивно (відступ = глибина стеку викликів):\n";
    int total = sum({4, 7, 2}, 0, 0);
    std::cout << "Разом: " << total << "\n";

    std::cout << "\n5! = " << factorial(5) << "\n";
    std::cout << "20! = " << factorial(20) << "\n";

    std::cout << "\nБез базового випадку рекурсія ніколи не зупиниться:\n"
                 "кожен виклик займає місце в стеку, і за мить програма впаде з «stack overflow».\n";
    return 0;
}
