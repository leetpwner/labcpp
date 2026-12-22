#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    double v, alpha;

    // Выходные данные
    double distance = 0;

    // Промежуточные данные
    double dy;
    double angle;
    double vx;
    double vy;

    // Ввод исходных данных
    cout << "Скорость в м/с: ";
    cin >> v;
    cout << "Угол в градусах: ";
    cin >> alpha;

    if (!cin || v <= 0 || alpha < 0 || alpha > 90)
        cout << "Некорректные данные\n";
    else
    {
        // Длина траектории тела
        const double pi = acos(-1.0);
        angle = alpha * pi / 180;
        vx = v * cos(angle);
        vy = v * sin(angle);
        for (int i = 1; i <= 10; ++i)
        {
            dy = vy - 9.81 * (i - 0.5);
            distance += hypot(vx, dy);
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Длина траектории в м = " << distance << endl;
    }
    return 0;
}
