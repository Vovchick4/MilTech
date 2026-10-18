// Урок 7. Алгоритм Дейкстри: найдешевший шлях, коли ребра мають вартість.
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

const double INF = 1e18;   // «нескінченність» — ще не знаємо, як туди дістатись

// Зважений граф: graph["A"]["B"] = вартість перельоту з A в B (хвилини з урахуванням вітру).
using WeightedGraph = std::unordered_map<std::string, std::unordered_map<std::string, double>>;

// Серед ще не оброблених вершин знайти ту, до якої зараз найдешевше.
std::string cheapest_unprocessed(const std::unordered_map<std::string, double>& costs,
                                 const std::unordered_map<std::string, bool>& processed)
{
    std::string best;
    double best_cost = INF;
    for (const auto& item : costs) {
        if (item.second < best_cost && processed.count(item.first) == 0) {
            best_cost = item.second;
            best = item.first;
        }
    }
    return best;    // "" якщо все оброблено
}

int main()
{
    WeightedGraph g;
    g["Старт"] = {{"A", 6}, {"B", 2}};
    g["A"] = {{"Фініш", 1}};
    g["B"] = {{"A", 3}, {"Фініш", 5}};
    g["Фініш"] = {};

    // 1. Таблиця вартостей: Старт = 0, сусіди Старту — як є, решта — нескінченність.
    std::unordered_map<std::string, double> costs = {{"A", 6}, {"B", 2}, {"Фініш", INF}};
    // 2. Таблиця «звідки прийшли» — щоб потім відновити шлях.
    std::unordered_map<std::string, std::string> parents = {{"A", "Старт"}, {"B", "Старт"}};
    std::unordered_map<std::string, bool> processed;

    std::cout << "Шлях Старт -> Фініш. Ребра: Старт-A 6, Старт-B 2, B-A 3, A-Фініш 1, B-Фініш 5\n\n";

    // 3. Поки є необроблені вершини — беремо найдешевшу і оновлюємо вартості її сусідів.
    std::string node = cheapest_unprocessed(costs, processed);
    while (node != "") {
        double cost = costs[node];
        std::cout << "Обробляємо " << node << " (вартість " << cost << ")\n";
        for (const auto& edge : g[node]) {
            const std::string& neighbour = edge.first;
            double new_cost = cost + edge.second;
            if (new_cost < costs[neighbour]) {                 // знайшли дешевший шлях до сусіда
                std::cout << "  до " << neighbour << " тепер " << new_cost << " (було "
                          << (costs[neighbour] >= INF ? std::string("∞") : std::to_string((int)costs[neighbour]))
                          << ") через " << node << "\n";
                costs[neighbour] = new_cost;
                parents[neighbour] = node;
            }
        }
        processed[node] = true;
        node = cheapest_unprocessed(costs, processed);
    }

    // 4. Відновлюємо шлях від Фінішу назад
    std::cout << "\nНайдешевший шлях коштує " << costs["Фініш"] << ": ";
    std::vector<std::string> path;
    std::string cur = "Фініш";
    while (cur != "Старт") {
        path.push_back(cur);
        cur = parents[cur];
    }
    path.push_back("Старт");
    for (int i = (int)path.size() - 1; i >= 0; i--) {
        std::cout << path[i] << (i > 0 ? " -> " : "\n");
    }
    std::cout << "\nBFS сказав би «Старт -> A -> Фініш» (2 ребра), але це коштує 7, а не 6.\n";
    return 0;
}
