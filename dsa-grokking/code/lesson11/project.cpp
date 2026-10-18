// Урок 11. Підсумковий проєкт: «Планувальник місії».
// Кожна функція — алгоритм з одного уроку. Заповни TODO, щоб усі перевірки стали [OK].
//   g++ -std=c++17 -Wall project.cpp -o project && ./project
#include <algorithm>
#include <queue>
#include <set>
#include <unordered_map>
#include "../common/check.hpp"

// Точка на карті: назва, координати (метри від бази), «цінність» розвідки і вага корисного вантажу для неї.
struct Target {
    std::string name;
    double x, y;
    int value;
    int payload_g;
};

// П1 (урок 1, бінарний пошук). Журнал заряду батареї за хвилинами, спадає: {100, 97, 93, ...}.
// Повернути ПЕРШУ хвилину, коли заряд став <= limit. Якщо такої немає — log.size().
// Увага: масив відсортований за СПАДАННЯМ.
int first_minute_below(const std::vector<int>& log, int limit)
{
    // TODO
    (void)log; (void)limit;
    return 0;
}

// П2 (урок 2/4, сортування). Відсортувати цілі за відстанню від бази (0,0), найближчі першими.
// Можна std::sort з функцією-порівнянням або власним quicksort.
std::vector<Target> sort_by_distance(std::vector<Target> targets)
{
    // TODO
    return targets;
}

// П3 (урок 5, хеш-таблиця). Чи є серед цілей дві з однаковою назвою?
bool has_duplicate_names(const std::vector<Target>& targets)
{
    // TODO
    (void)targets;
    return false;
}

// П4 (урок 6, BFS). Карта: '.' вільно, '#' заборонено. Найменша кількість кроків (4 напрямки)
// з (r1,c1) до (r2,c2), або -1.
int steps_on_map(const std::vector<std::string>& map, int r1, int c1, int r2, int c2)
{
    // TODO
    (void)map; (void)r1; (void)c1; (void)r2; (void)c2;
    return -1;
}

// П5 (урок 7, Дейкстра). Граф зон з вартістю перельоту. Мінімальна вартість від start до goal або -1.
using WeightedGraph = std::unordered_map<std::string, std::unordered_map<std::string, double>>;
double cheapest_route(const WeightedGraph& g, const std::string& start, const std::string& goal)
{
    // TODO
    (void)g; (void)start; (void)goal;
    return -1;
}

// П6 (урок 8, жадібний). Польотні вікна [start, end): максимальна кількість без перетинів.
struct Window { int start, end; };
int max_missions(std::vector<Window> w)
{
    // TODO
    (void)w;
    return 0;
}

// П7 (урок 9, динамічне програмування). Дрон підіймає capacity_g грамів. Обрати цілі (кожну не більше
// одного разу) так, щоб сума value була максимальною, а сума payload_g не перевищила capacity_g.
int best_payload_value(const std::vector<Target>& targets, int capacity_g)
{
    // TODO
    (void)targets; (void)capacity_g;
    return 0;
}

// П8 (урок 10, KNN). Класифікувати об'єкт за k найближчими відомими: мітка більшості.
struct Object { std::string label; double speed, size; };
std::string classify(const std::vector<Object>& known, const Object& unknown, int k)
{
    // TODO
    (void)known; (void)unknown; (void)k;
    return "";
}

int main()
{
    check(first_minute_below({100, 97, 93, 88, 80, 71, 60, 48}, 75) == 5, "П1 заряд <= 75% на 5-й хвилині");
    check(first_minute_below({100, 97, 93}, 10) == 3, "П1 не падав нижче -> size()");
    check(first_minute_below({100, 97, 93}, 100) == 0, "П1 одразу");

    std::vector<Target> t = {{"Міст", 300, 400, 8, 1500}, {"Склад", 30, 40, 5, 1000}, {"Вишка", 0, 120, 3, 500}, {"Поле", 600, 800, 6, 2000}};
    auto sorted = sort_by_distance(t);
    check(sorted[0].name == "Склад" && sorted[1].name == "Вишка" && sorted[2].name == "Міст" && sorted[3].name == "Поле", "П2 за відстанню");

    check(has_duplicate_names(t) == false, "П3 без дублів");
    check(has_duplicate_names({{"A", 0, 0, 0, 0}, {"B", 0, 0, 0, 0}, {"A", 1, 1, 1, 1}}) == true, "П3 є дубль");

    std::vector<std::string> map = {"....#", ".##.#", "....#", "#.#.."};
    check(steps_on_map(map, 0, 0, 3, 4) == 7, "П4 BFS 7 кроків");
    check(steps_on_map({".#.", ".#.", ".#."}, 0, 0, 0, 2) == -1, "П4 стіна");

    WeightedGraph g;
    g["База"] = {{"Ліс", 4}, {"Річка", 1}};
    g["Річка"] = {{"Ліс", 2}, {"Міст", 7}};
    g["Ліс"] = {{"Міст", 1}};
    g["Міст"] = {};
    check(near(cheapest_route(g, "База", "Міст"), 4), "П5 База->Річка->Ліс->Міст = 4");
    check(near(cheapest_route(g, "Міст", "База"), -1), "П5 назад шляху немає");

    check(max_missions({{9, 11}, {10, 12}, {11, 13}, {13, 14}, {8, 15}}) == 3, "П6 три місії");

    check(best_payload_value(t, 2500) == 13, "П7 2.5 кг -> Міст + Склад = 13");
    check(best_payload_value(t, 5000) == 22, "П7 5 кг -> усе, 22");
    check(best_payload_value(t, 400) == 0, "П7 нічого не влазить");

    std::vector<Object> known = {{"дрон", 15, 0.5}, {"дрон", 20, 0.6}, {"дрон", 12, 0.4}, {"птах", 8, 0.3}, {"птах", 10, 0.2}, {"птах", 6, 0.4}};
    check(classify(known, {"?", 18, 0.5}, 3) == "дрон", "П8 дрон");
    check(classify(known, {"?", 9, 0.3}, 3) == "птах", "П8 птах");

    int rc = finish();
    if (rc == 0) {
        std::cout << "\n===== ПЛАН МІСІЇ =====\n";
        std::cout << "Цілі за відстанню: ";
        for (int i = 0; i < (int)sorted.size(); i++) std::cout << sorted[i].name << (i + 1 < (int)sorted.size() ? " -> " : "\n");
        std::cout << "Вантаж на 2.5 кг дає цінність " << best_payload_value(t, 2500) << "\n";
        std::cout << "Найдешевший шлях База->Міст: " << cheapest_route(g, "База", "Міст") << " хв\n";
        std::cout << "Повертатися при заряді <= 75%: хвилина " << first_minute_below({100, 97, 93, 88, 80, 71, 60, 48}, 75) << "\n";
    }
    return rc;
}
