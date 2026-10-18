// Урок 7. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include <algorithm>
#include <unordered_map>
#include "../common/check.hpp"

const double INF = 1e18;
using WeightedGraph = std::unordered_map<std::string, std::unordered_map<std::string, double>>;

// 7.1 Алгоритм Дейкстри: найменша вартість шляху від start до goal, або -1, якщо шляху немає.
// Переписати з example.cpp так, щоб працював для БУДЬ-ЯКОГО графа і start.
// Підказка: спершу всі вершини графа отримують вартість INF, start — 0.
double dijkstra_cost(const WeightedGraph& g, const std::string& start, const std::string& goal)
{
    // TODO
    (void)g; (void)start; (void)goal;
    return -1;
}

// 7.2 Той самий Дейкстра, але повернути ШЛЯХ як список вершин (порожній, якщо шляху немає).
std::vector<std::string> dijkstra_path(const WeightedGraph& g, const std::string& start, const std::string& goal)
{
    std::vector<std::string> path;
    // TODO
    (void)g; (void)start; (void)goal;
    return path;
}

// 7.3 Перетворити карту-сітку на вартість: '.' = 1, '~' (вітер) = 3, '#' = не можна.
// Повернути найдешевший шлях з (r1,c1) до (r2,c2), або -1. Вартість — сума вартостей клітинок,
// у які ВХОДИМО (стартова не рахується). Рух: вгору/вниз/вліво/вправо.
// Підказка: це Дейкстра на неявному графі. Таблиця dist[r][c], «необроблені» — ті, що ще не позначені.
double grid_cost(const std::vector<std::string>& map, int r1, int c1, int r2, int c2)
{
    // TODO
    (void)map; (void)r1; (void)c1; (void)r2; (void)c2;
    return -1;
}

int main()
{
    WeightedGraph g;
    g["Старт"] = {{"A", 6}, {"B", 2}};
    g["A"] = {{"Фініш", 1}};
    g["B"] = {{"A", 3}, {"Фініш", 5}};
    g["Фініш"] = {};
    g["Острів"] = {};

    check(near(dijkstra_cost(g, "Старт", "Фініш"), 6), "7.1 Старт->Фініш = 6");
    check(near(dijkstra_cost(g, "B", "Фініш"), 4), "7.1 B->Фініш = 4 (через A)");
    check(near(dijkstra_cost(g, "Старт", "Острів"), -1), "7.1 недосяжно -> -1");
    check(near(dijkstra_cost(g, "Фініш", "Фініш"), 0), "7.1 сам до себе = 0");

    check(dijkstra_path(g, "Старт", "Фініш") == std::vector<std::string>({"Старт", "B", "A", "Фініш"}), "7.2 шлях");
    check(dijkstra_path(g, "Старт", "Острів").empty(), "7.2 шляху немає");

    std::vector<std::string> map = {
        "S~~~G",
        ".###.",
        ".....",
    };
    check(near(grid_cost(map, 0, 0, 0, 4), 8), "7.3 обхід дешевший (8), ніж через вітер (10)");
    check(near(grid_cost({"S.G"}, 0, 0, 0, 2), 2), "7.3 прямо");
    check(near(grid_cost({"S#G"}, 0, 0, 0, 2), -1), "7.3 стіна");
    return finish();
}
