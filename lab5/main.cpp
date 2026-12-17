#include <fstream>
#include <iostream>

int main(int argc, char* argv[]) {
    const int maxSize = 1000;
    int a[maxSize];
    int exitCode = 0;
    int n = 0;
    int k = 0;

    if (argc != 3) {
        std::cerr << "Нужно указать входной и выходной файлы.\n";
        exitCode = 1;
    } else {
        std::ifstream input(argv[1]);
        if (!input) {
            std::cerr << "Невозможно открыть файл '" << argv[1] << "' для чтения.\n";
            exitCode = 1;
        } else {
            const bool validSize = (input >> n) && n >= 1 && n <= maxSize;
            if (validSize) {
                for (int i = 0; i < n && input; ++i) {
                    input >> a[i];
                }
                input >> k;
            }

            if (!validSize || !input) {
                std::cerr << "Некорректные входные данные в файле '" << argv[1] << "'.\n";
                exitCode = 1;
            } else if (k == 0) {
                std::cerr << "Делитель k должен быть ненулевым.\n";
                exitCode = 1;
            }
        }
    }

    if (exitCode == 0) {
        int end = n;
        for (int pos = n - 1; pos >= 0 && end == n; --pos) {
            if (a[pos] < 0) {
                end = pos;
            }
        }

        bool found = false;
        int maximum = 0;
        for (int i = 0; i < end; ++i) {
            if (static_cast<long long>(a[i]) % k == 0 && (!found || a[i] > maximum)) {
                maximum = a[i];
                found = true;
            }
        }

        std::ofstream output(argv[2]);
        if (!output) {
            std::cerr << "Невозможно открыть файл '" << argv[2] << "' для записи.\n";
            exitCode = 1;
        } else {
            if (found) {
                output << "Максимальный элемент = " << maximum << '\n';
            } else {
                output << "Подходящих элементов нет.\n";
            }

            output.close();
            if (!output) {
                std::cerr << "Ошибка записи в файл '" << argv[2] << "'.\n";
                exitCode = 1;
            }
        }
    }

    return exitCode;
}
