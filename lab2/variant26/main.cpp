#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double d, liquid, metal;

    // Выходные данные
    double mass = 0;

    // Промежуточные данные
    double r;
    double outer;
    double inside;

    // Ввод исходных данных
    cout << "Число резервуаров: ";
    cin >> n;
    cout << "Толщина стенки: ";
    cin >> d;
    cout << "Плотность жидкости: ";
    cin >> liquid;
    cout << "Плотность стенок: ";
    cin >> metal;

    if (!cin || n <= 0 || d <= 0 || liquid <= 0 || metal <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Масса заполненных резервуаров
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            r = i + 3.0;
            outer = r + d;
            inside = 4 * pi * r * r * r / 3;
            mass += liquid * inside + metal * (4 * pi * outer * outer * outer / 3 - inside);
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общая масса = " << mass << endl;
    }
    return 0;
}
