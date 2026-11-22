// Пошук шляху на карті (урок 2) і буферна зона (урок 3).
#pragma once

#include <vector>

#include "grid.hpp"

// Найкоротший шлях від from до to в обхід зон (BFS, 4 сусіди).
// Повертає клітинки по порядку, включно з from і to. Шляху немає — порожній вектор.
std::vector<Cell> find_path(const Grid& grid, Cell from, Cell to);

// Скільки кроків від from до кожної клітинки (-1 = недосяжна). Те саме BFS, але без шляху.
std::vector<std::vector<int>> distances_from(const Grid& grid, Cell from);

// Нова карта, де навколо кожної зони '#' додано margin клітинок буфера '+'.
// Дім і цілі буфером не затираються.
Grid add_buffer(const Grid& grid, int margin);
