#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// ---------- Оголошення функцій (до main) ----------
int read_int(const char *msg, int lo, int hi);          // введення цілого з перевіркою діапазону
double read_double(const char *msg, double lo, double hi); // введення дійсного з перевіркою діапазону
bool in_figure(double a, double x, double y);           // чи потрапляє точка у фігуру 9 варіанту
void task1();                                           // завдання 1: кількість точок у фігурі
void task2();                                           // завдання 2: підрахунок ряду (табл.2, вар.1)
void task3();                                           // завдання 3: дослідження ряду (табл.3, вар.11)

int main() {
    int menu;                                           // номер завдання
    do {                                                // меню для багаторазового виконання
        cout << endl << "Task number (1, 2, 3; -1 - exit): ";
        cin >> menu;
        if (cin.fail()) {                               // введено не число
            cin.clear();                                // скидаємо помилку потоку
            cin.ignore(10000, '\n');                    // очищаємо буфер
            menu = 0;
        }
        switch (menu) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case -1: cout << "Exit ..." << endl; break;
            default: cout << "Wrong task!" << endl;
        }
    } while (menu != -1);                               // поки не -1
    return 0;
}

// ---------- Визначення функцій (після main) ----------

// Введення цілого числа у діапазоні [lo, hi]; повторює запит, поки значення некоректне
int read_int(const char *msg, int lo, int hi) {
    int v;
    cout << msg;
    cin >> v;
    while (cin.fail() || v < lo || v > hi) {            // перевірка коректності
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Wrong value! Enter again: ";
        cin >> v;
    }
    return v;
}

// Введення дійсного числа у діапазоні [lo, hi]; повторює запит, поки значення некоректне
double read_double(const char *msg, double lo, double hi) {
    double v;
    cout << msg;
    cin >> v;
    while (cin.fail() || v < lo || v > hi) {            // перевірка коректності
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Wrong value! Enter again: ";
        cin >> v;
    }
    return v;
}

// Фігура 9 варіанту: квадрат зі стороною a, верхня сторона лежить на осі x,
// центр кола (0, -a/2), радіус a/2. Світло-зелена область складається з трьох частин
// (відносно центра кола): повний сектор, половина сектора, правий трикутний сектор.
bool in_figure(double a, double x, double y) {
    double xc = 0, yc = -a / 2, r = a / 2;
    double dx = x - xc, dy = y - yc;                    // координати відносно центра
    bool inCircle = dx * dx + dy * dy <= r * r;         // всередині кола
    bool fullSector = dx <= 0 && dy >= 0;               // частина 1
    bool halfSector = dx <= 0 && dy < 0 && dy >= dx;    // частина 2
    bool rightPart = dx > 0 && dy >= dx;                // частина 3
    return inCircle && (fullSector || halfSector || rightPart);
}

// Завдання 1: дано n точок (xi, yi); визначити, скільки з них у фігурі 9 варіанту
void task1() {
    cout << "************* Task 1 (Geom 9) *****************" << endl;
    double a = read_double("Side of square a (0 < a <= 100): ", 0.000001, 100);
    int n = read_int("Number of points n (1..100): ", 1, 100);
    int count = 0;                                      // лічильник точок у фігурі
    for (int i = 1; i <= n; i++) {                      // параметризований цикл по точках
        double x = read_double("x = ", -100, 100);
        double y = read_double("y = ", -100, 100);
        if (in_figure(a, x, y)) count++;                // якщо точка у фігурі - збільшуємо лічильник
    }
    cout << "Points in the light green area: " << count << endl;
}

// Завдання 2: x - x^3/3! + x^5/5! - ... + (-1)^(n+1) x^(2n-1)/(2n-1)!
// Вивести кожний четвертий елемент (варіант 1 - непарний)
void task2() {
    cout << "************* Task 2 (Table 2, variant 1) *****************" << endl;
    double x = read_double("x (-100..100): ", -100, 100);
    int n = read_int("n (1..100): ", 1, 100);
    double term = x;                                    // перший елемент ряду
    double sum = x;                                     // сума
    if (1 % 4 == 0) cout << "Element 1 = " << term << endl;
    for (int k = 2; k <= n; k++) {                      // параметризований цикл
        term = -term * x * x / ((2.0 * k - 2) * (2.0 * k - 1)); // наступний елемент через попередній
        sum += term;                                    // додаємо до суми
        if (k % 4 == 0)                                 // кожний четвертий елемент
            cout << "Element " << k << " = " << term << endl;
    }
    cout << "Sum = " << setprecision(15) << sum << endl;
}

// Завдання 3: ряд sum (2n+1)! / (1*4*7*...*(3n-2)), n = 1, 2, ...
// Цикл закінчується, коли |un| < e (збіжний) або |un| > g (розбіжний)
void task3() {
    cout << "************* Task 3 (Table 3, variant 11) *****************" << endl;
    const double e = 1e-5;                              // мала величина для збіжного ряду
    const double g = 1e5;                               // велика величина для розбіжного ряду
    int M = read_int("Print step M (1..10): ", 1, 10);
    int n = 1;                                          // номер елемента
    double u = 6.0;                                     // u1 = 3! / 1 = 6
    double sum = u;                                     // сума ряду
    cout << fixed << setprecision(15);
    cout << "n=1 u=" << u << " sum=" << sum << endl;
    while (fabs(u) >= e && fabs(u) <= g) {              // цикл з передумовою
        n++;
        // u(n) = u(n-1) * (2n)(2n+1) / (3n-2)
        u = u * (2.0 * n) * (2.0 * n + 1) / (3.0 * n - 2);
        sum += u;                                       // наростаюча сума
        if (n % M == 0) cout << "n=" << n << " u=" << u << " sum=" << sum << endl;
    }
    cout << "Last: n=" << n << " u=" << u << endl;
    if (fabs(u) > g) cout << "Series DIVERGES (|un| > g)." << endl;
    else cout << "Series CONVERGES (|un| < e)." << endl;
    cout << "Sum = " << sum << endl;
}
