#include "grid.hpp"

#include <cctype>
#include <fstream>
#include <iostream>

bool operator==(const Cell& a, const Cell& b)
{
    return a.row == b.row && a.col == b.col;
}

bool operator!=(const Cell& a, const Cell& b)
{
    return !(a == b);
}

bool Grid::in_bounds(Cell c) const
{
    return c.row >= 0 && c.col >= 0 && c.row < rows && c.col < cols;
}

bool Grid::is_free(Cell c) const
{
    if (!in_bounds(c)) {
        return false;            // спершу межі, і лише потім звертаємось до cells!
    }
    char ch = cells[c.row][c.col];
    return ch != ZONE && ch != BUFFER;
}

// Формат файлу:
//   // коментар
//   CELL 20          <- розмір клітинки в метрах (необов'язково, за замовчуванням 20)
//   S....#....G      <- рядки карти, верхній рядок = північ
bool load_grid(const std::string& path, Grid& grid, std::string& error)
{
    std::ifstream file(path);
    if (!file) {
        error = "не вдалося відкрити файл " + path;
        return false;
    }

    grid = Grid{};
    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        line_number++;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();                       // файли з Windows закінчуються на \r\n
        }
        if (line.empty() || line.rfind("//", 0) == 0) {
            continue;                              // порожній рядок або коментар
        }
        if (line.rfind("CELL ", 0) == 0) {
            grid.cell_m = std::stod(line.substr(5));
            continue;
        }
        if (grid.cols == 0) {
            grid.cols = static_cast<int>(line.size());
        } else if (static_cast<int>(line.size()) != grid.cols) {
            error = "рядок " + std::to_string(line_number) + ": довжина " + std::to_string(line.size()) +
                    ", а має бути " + std::to_string(grid.cols) + " (усі рядки карти однакової довжини)";
            return false;
        }

        int row = grid.rows;
        for (int col = 0; col < grid.cols; col++) {
            char ch = line[col];
            if (ch == START) {
                if (grid.start.row != -1) {
                    error = "на карті дві літери S, а дім може бути лише один";
                    return false;
                }
                grid.start = Cell{row, col};
            } else if (std::isupper(static_cast<unsigned char>(ch))) {
                if (grid.targets.count(ch) > 0) {
                    error = std::string("ціль ") + ch + " зустрічається двічі";
                    return false;
                }
                grid.targets[ch] = Cell{row, col};
            } else if (ch != FREE && ch != ZONE) {
                error = "рядок " + std::to_string(line_number) + ": невідомий символ '" + std::string(1, ch) + "'";
                return false;
            }
        }
        grid.cells.push_back(line);
        grid.rows++;
    }

    if (grid.rows == 0) {
        error = "карта порожня";
        return false;
    }
    if (grid.start.row == -1) {
        error = "на карті немає S (точки старту)";
        return false;
    }
    if (grid.cell_m <= 0) {
        error = "CELL має бути більше нуля";
        return false;
    }
    return true;
}

void print_grid(const Grid& grid, const std::vector<Cell>& path)
{
    std::vector<std::string> picture = grid.cells;
    for (const Cell& c : path) {
        char& ch = picture[c.row][c.col];
        if (ch == FREE || ch == BUFFER) {      // S і літери цілей не затираємо
            ch = '*';
        }
    }
    for (const std::string& row : picture) {
        std::cout << "  " << row << "\n";
    }
}
