// Урок 6. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include <algorithm>
#include <queue>
#include <unordered_map>
#include "../common/check.hpp"

using Graph = std::unordered_map<std::string, std::vector<std::string>>;

// 6.1 Чи можна дістатися з start до goal (неважливо, за скільки кроків)? BFS, повернути true/false.
bool reachable(const Graph& g, const std::string& start, const std::string& goal)
{
    // TODO
    (void)g; (void)start; (void)goal;
    return false;
}

// 6.2 Скільки станцій ЗАГАЛОМ досяжні зі start (включно зі start)?
int reachable_count(const Graph& g, const std::string& start)
{
    // TODO: той самий BFS, рахуй кожну, кого кладеш у чергу
    (void)g; (void)start;
    return 0;
}

// 6.3 Найкоротший шлях як СПИСОК станцій: {"Дрон", "Ретранслятор-1", "Вишка", "Штаб"}.
// Якщо шляху немає — порожній вектор.
// Підказка: під час BFS запам'ятовуй parent[сусід] = current ("звідки прийшли"),
// потім пройди від goal назад до start і розверни.
std::vector<std::string> shortest_path(const Graph& g, const std::string& start, const std::string& goal)
{
    std::vector<std::string> path;
    // TODO
    (void)g; (void)start; (void)goal;
    return path;
}

// 6.4 Карта-сітка: '.' вільно, '#' перешкода. Найменша кількість кроків (вгору/вниз/вліво/вправо)
// від клітинки (r1, c1) до (r2, c2), або -1.
// Це той самий BFS, тільки «сусіди» — 4 сусідні клітинки, а «вже бачили» — таблиця dist[r][c] = -1.
int grid_steps(const std::vector<std::string>& map, int r1, int c1, int r2, int c2)
{
    // TODO
    (void)map; (void)r1; (void)c1; (void)r2; (void)c2;
    return -1;
}

int main()
{
    Graph g;
    g["Дрон"] = {"Р1", "Р2"};
    g["Р1"] = {"Дрон", "Вишка"};
    g["Р2"] = {"Дрон", "Вишка", "Авто"};
    g["Вишка"] = {"Р1", "Р2", "Штаб"};
    g["Авто"] = {"Р2"};
    g["Штаб"] = {"Вишка"};
    g["Острів"] = {};

    check(reachable(g, "Дрон", "Штаб") == true, "6.1 Дрон -> Штаб");
    check(reachable(g, "Дрон", "Острів") == false, "6.1 Дрон -> Острів");
    check(reachable(g, "Штаб", "Штаб") == true, "6.1 сам до себе");

    check(reachable_count(g, "Дрон") == 6, "6.2 з Дрона досяжні 6");
    check(reachable_count(g, "Острів") == 1, "6.2 з Острова — тільки він сам");

    auto path = shortest_path(g, "Дрон", "Штаб");
    check(path.size() == 4 && path[0] == "Дрон" && path[3] == "Штаб" && path[2] == "Вишка", "6.3 шлях з 4 станцій");
    check(shortest_path(g, "Дрон", "Острів").empty(), "6.3 шляху немає");
    check(shortest_path(g, "Авто", "Авто") == std::vector<std::string>({"Авто"}), "6.3 start == goal");

    std::vector<std::string> map = {
        "....#",
        ".##.#",
        "....#",
        "#.#..",
    };
    check(grid_steps(map, 0, 0, 3, 4) == 7, "6.4 (0,0)->(3,4) = 7");
    check(grid_steps(map, 0, 0, 0, 0) == 0, "6.4 старт = ціль");
    check(grid_steps({".#.", ".#.", ".#."}, 0, 0, 0, 2) == -1, "6.4 стіна");
    return finish();
}
