// Карта-сітка: читання з файлу, друк, перевірки клітинок.
#pragma once

#include <map>
#include <string>
#include <vector>

struct Cell {
    int row;
    int col;
};

bool operator==(const Cell& a, const Cell& b);
bool operator!=(const Cell& a, const Cell& b);

// Символи на карті
const char FREE = '.';        // можна літати
const char ZONE = '#';        // заборонена зона
const char BUFFER = '+';      // «запас» навколо зони (додає програма, урок 3)
const char START = 'S';       // старт = дім (точка зльоту)

struct Grid {
    int rows = 0;
    int cols = 0;
    double cell_m = 20.0;                 // розмір однієї клітинки в метрах
    std::vector<std::string> cells;       // cells[рядок][стовпець]
    Cell start{-1, -1};
    std::map<char, Cell> targets;         // цілі: 'G' або 'A', 'B', 'C'...

    // Чи клітинка взагалі на карті.
    bool in_bounds(Cell c) const;
    // Чи можна туди літати: на карті і не зона / не буфер.
    bool is_free(Cell c) const;
};

// Прочитати карту з текстового файлу. Якщо щось не так — повертає false і пише причину в error.
bool load_grid(const std::string& path, Grid& grid, std::string& error);

// Надрукувати карту. Клітинки шляху (якщо передані) малюються як '*'.
void print_grid(const Grid& grid, const std::vector<Cell>& path = {});
