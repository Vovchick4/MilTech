// Урок 10. Вправи. Заповни TODO.
//   g++ -std=c++17 -Wall exercises.cpp -o exercises && ./exercises
#include <algorithm>
#include "../common/check.hpp"

struct Object {
    std::string label;
    double speed;
    double size;
};

// 10.1 Відстань між об'єктами у просторі ознак (швидкість, розмір) — теорема Піфагора.
double distance(const Object& a, const Object& b)
{
    // TODO
    (void)a; (void)b;
    return 0.0;
}

// 10.2 Індекс НАЙБЛИЖЧОГО відомого об'єкта до unknown (k = 1).
int nearest(const std::vector<Object>& known, const Object& unknown)
{
    // TODO
    (void)known; (void)unknown;
    return 0;
}

// 10.3 Класифікація за k найближчими: повернути мітку, яка зустрічається частіше серед k сусідів.
// Мітки — лише "дрон" і "птах". k непарне, тому нічиї не буде.
std::string classify(const std::vector<Object>& known, const Object& unknown, int k)
{
    // TODO
    (void)known; (void)unknown; (void)k;
    return "";
}

// 10.4 (★) Регресія: передбачити ЧИСЛО, а не мітку. Відомі об'єкти мають «вагу» (поле size тут — вага в кг),
// а speed — потужність мотора. Для невідомого об'єкта з потужністю unknown_power повернути
// СЕРЕДНЮ вагу k найближчих за потужністю.
// Приклад: відомі (потужність, вага): (100, 1.0), (200, 2.0), (300, 3.0), (400, 4.0); k = 2, потужність 250 -> (2.0 + 3.0) / 2 = 2.5
double predict_weight(const std::vector<Object>& known, double unknown_power, int k)
{
    // TODO: відстань тут — лише |speed - unknown_power|
    (void)known; (void)unknown_power; (void)k;
    return 0.0;
}

int main()
{
    Object a = {"", 0, 0}, b = {"", 3, 4};
    check(near(distance(a, b), 5.0), "10.1 distance 3-4-5");

    std::vector<Object> known = {
        {"дрон", 15, 0.5}, {"дрон", 20, 0.6}, {"дрон", 12, 0.4}, {"дрон", 25, 0.8},
        {"птах", 8, 0.3},  {"птах", 10, 0.2}, {"птах", 6, 0.4},  {"птах", 12, 0.3},
    };
    check(nearest(known, {"?", 19, 0.6}) == 1, "10.2 найближчий до (19, 0.6) — дрон #1");
    check(nearest(known, {"?", 6.5, 0.38}) == 6, "10.2 найближчий до (6.5, 0.38) — птах #6");

    check(classify(known, {"?", 18, 0.5}, 3) == "дрон", "10.3 A — дрон");
    check(classify(known, {"?", 9, 0.3}, 3) == "птах", "10.3 B — птах");
    check(classify(known, {"?", 12, 0.35}, 1) == "дрон" || classify(known, {"?", 12, 0.35}, 1) == "птах",
          "10.3 k=1 повертає якусь мітку");

    std::vector<Object> motors = {{"", 100, 1.0}, {"", 200, 2.0}, {"", 300, 3.0}, {"", 400, 4.0}};
    check(near(predict_weight(motors, 250, 2), 2.5), "10.4 потужність 250 -> 2.5 кг");
    check(near(predict_weight(motors, 100, 1), 1.0), "10.4 точно відома -> 1.0");
    check(near(predict_weight(motors, 1000, 4), 2.5), "10.4 усі чотири -> середнє 2.5");
    return finish();
}
