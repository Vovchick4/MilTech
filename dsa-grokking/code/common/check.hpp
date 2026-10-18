#pragma once
// Маленький помічник для перевірок у вправах. Підключається як #include "../common/check.hpp"
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int g_failed = 0;

void check(bool ok, const std::string& name)
{
    if (ok) {
        std::cout << "[OK]   " << name << "\n";
    } else {
        std::cout << "[FAIL] " << name << "\n";
        g_failed = g_failed + 1;
    }
}

bool near(double a, double b, double eps = 1e-9) { return std::fabs(a - b) < eps; }

int finish()
{
    std::cout << "\nПомилок: " << g_failed << "\n";
    return g_failed == 0 ? 0 : 1;
}

// Надрукувати вектор чисел: {1, 2, 3}
template <typename T>
void print_vector(const std::vector<T>& v)
{
    std::cout << "{";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "}";
}
