#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double r;

    // Выходные данные
    double volume = 0;

    // Промежуточные данные
    double h;

    // Ввод исходных данных
    cout << "Число резервуаров: ";
    cin >> n;
    cout << "Внутренний радиус в см: ";
    cin >> r;

    if (!cin || n <= 0 || r <= 0 || 10.0 + n > 2 * r)
        cout << "Некорректные данные\n";
    else
    {
        // Жидкость в шарообразных резервуарах
        for (long long i = 1; i <= n; ++i)
        {
            h = 10.0 + i;
            volume += h * h * (r - h / 3);
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общий объём = " << volume << endl;
    }
    return 0;
}
