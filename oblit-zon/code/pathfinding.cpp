#include "pathfinding.hpp"

#include <algorithm>
#include <cstdlib>
#include <queue>

// Зсуви до 4 сусідів: північ, південь, захід, схід.
const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

std::vector<std::vector<int>> distances_from(const Grid& grid, Cell from)
{
    std::vector<std::vector<int>> dist(grid.rows, std::vector<int>(grid.cols, -1));
    if (!grid.is_free(from)) {
        return dist;
    }
    std::queue<Cell> q;
    q.push(from);
    dist[from.row][from.col] = 0;
    while (!q.empty()) {
        Cell cur = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            Cell next{cur.row + DR[k], cur.col + DC[k]};
            if (grid.is_free(next) && dist[next.row][next.col] == -1) {
                dist[next.row][next.col] = dist[cur.row][cur.col] + 1;
                q.push(next);
            }
        }
    }
    return dist;
}

std::vector<Cell> find_path(const Grid& grid, Cell from, Cell to)
{
    if (!grid.is_free(from) || !grid.is_free(to)) {
        return {};
    }

    // Той самий BFS, що в dsa-novachky, урок 8: dist + parent.
    std::vector<std::vector<int>> dist(grid.rows, std::vector<int>(grid.cols, -1));
    std::vector<std::vector<Cell>> parent(grid.rows, std::vector<Cell>(grid.cols, Cell{-1, -1}));

    std::queue<Cell> q;
    q.push(from);
    dist[from.row][from.col] = 0;

    while (!q.empty()) {
        Cell cur = q.front();
        q.pop();
        if (cur == to) {
            break;                                   // ціль знайдено — далі шукати не треба
        }
        for (int k = 0; k < 4; k++) {
            Cell next{cur.row + DR[k], cur.col + DC[k]};
            if (grid.is_free(next) && dist[next.row][next.col] == -1) {
                dist[next.row][next.col] = dist[cur.row][cur.col] + 1;
                parent[next.row][next.col] = cur;
                q.push(next);
            }
        }
    }

    if (dist[to.row][to.col] == -1) {
        return {};                                   // хвиля не дійшла до цілі
    }

    // Ідемо від цілі назад по parent до старту, потім розвертаємо.
    std::vector<Cell> path;
    for (Cell c = to; c != from; c = parent[c.row][c.col]) {
        path.push_back(c);
    }
    path.push_back(from);
    std::reverse(path.begin(), path.end());
    return path;
}

Grid add_buffer(const Grid& grid, int margin)
{
    Grid result = grid;
    for (int r = 0; r < grid.rows; r++) {
        for (int c = 0; c < grid.cols; c++) {
            if (grid.cells[r][c] != ZONE) {
                continue;
            }
            // Квадрат (2*margin+1) x (2*margin+1) навколо зони — теж не літаємо.
            for (int dr = -margin; dr <= margin; dr++) {
                for (int dc = -margin; dc <= margin; dc++) {
                    Cell n{r + dr, c + dc};
                    if (grid.in_bounds(n) && result.cells[n.row][n.col] == FREE) {
                        result.cells[n.row][n.col] = BUFFER;
                    }
                }
            }
        }
    }
    return result;
}
