#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double v;

    // Выходные данные
    double ratio;

    // Промежуточные данные
    double scale;
    double total;
    double largest;

    // Ввод исходных данных
    cout << "Число вложенных матрёшек: ";
    cin >> n;
    cout << "Объём наименьшей: ";
    cin >> v;

    if (!cin || n <= 0 || v <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Объём матрёшек
        total = v;
        largest = v;
        for (long long i = 1; i <= n; ++i)
        {
            scale = 1 + 0.3 * i;
            largest = scale * scale * scale * v;
            total += largest;
        }
        ratio = total / largest;

        // Вывод результатов
        cout << fixed << setprecision(2) << "Коэффициент увеличения = " << ratio << endl;
    }
    return 0;
}
