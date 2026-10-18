// Урок 6. Пошук у ширину (BFS): найкоротший шлях у графі.
//   g++ -std=c++17 -Wall example.cpp -o example && ./example
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

// Граф: хто з ким має радіозв'язок. Ключ — станція, значення — список сусідів.
using Graph = std::unordered_map<std::string, std::vector<std::string>>;

// BFS від start до goal. Повертає кількість «стрибків» (ретрансляцій) або -1.
int bfs(const Graph& graph, const std::string& start, const std::string& goal)
{
    std::queue<std::string> q;                       // черга тих, кого треба перевірити
    std::unordered_map<std::string, int> hops;       // скільки стрибків до станції; також «вже бачили»
    q.push(start);
    hops[start] = 0;

    while (!q.empty()) {
        std::string current = q.front();
        q.pop();
        std::cout << "  перевіряємо " << current << " (стрибків: " << hops[current] << ")\n";
        if (current == goal) {
            return hops[current];
        }
        // усіх сусідів, яких ще не бачили, — в кінець черги
        const std::vector<std::string>& neighbours = graph.at(current);
        for (int i = 0; i < (int)neighbours.size(); i++) {
            const std::string& n = neighbours[i];
            if (hops.count(n) == 0) {                // ще не бачили
                hops[n] = hops[current] + 1;
                q.push(n);
            }
        }
    }
    return -1;                                        // черга спорожніла, а goal не знайшли
}

int main()
{
    // Станції і радіолінки між ними (двосторонні)
    Graph g;
    g["Дрон"] = {"Ретранслятор-1", "Ретранслятор-2"};
    g["Ретранслятор-1"] = {"Дрон", "Вишка"};
    g["Ретранслятор-2"] = {"Дрон", "Вишка", "Авто"};
    g["Вишка"] = {"Ретранслятор-1", "Ретранслятор-2", "Штаб"};
    g["Авто"] = {"Ретранслятор-2"};
    g["Штаб"] = {"Вишка"};
    g["Острів"] = {};                                  // ні з ким не з'єднаний

    std::cout << "Шукаємо, за скільки стрибків сигнал з Дрона дійде до Штабу:\n";
    int hops = bfs(g, "Дрон", "Штаб");
    std::cout << "Відповідь: " << hops << " стрибки\n";

    std::cout << "\nА до Острова?\n";
    int to_island = bfs(g, "Дрон", "Острів");
    std::cout << "Відповідь: " << to_island << " (шляху немає)\n";

    std::cout << "\nЧому саме черга? Спочатку перевіряємо ВСІХ на відстані 1, потім усіх на відстані 2...\n"
                 "Тому перший знайдений шлях — найкоротший. Зі стеком так не вийшло б.\n";
    return 0;
}
