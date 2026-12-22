#include <fstream>
#include <iostream>

int main(int argc, char* argv[]) {
    const int maxSize = 20;
    int a[maxSize];
    int size, t;
    int status = 1;

    if (argc < 3) {
        std::cerr << "Недостаточно параметров!\n";
    } else {
        std::ifstream input(argv[1]);
        if (!input) {
            std::cerr << "Невозможно открыть файл '" << argv[1] << "' для чтения\n";
        } else {
            bool valid = (input >> size) && size >= 1 && size <= maxSize;
            for (int i = 0; valid && i < size; ++i) {
                valid = static_cast<bool>(input >> a[i]);
            }
            valid = valid && (input >> t);
            input.close();

            if (!valid) {
                std::cerr << "Некорректные входные данные\n";
            } else {
                // А1. Определяем границу поиска.
                int it = -1;
                for (int i = 0; i < size && it == -1; ++i) {
                    if (a[i] > t) {
                        it = i;
                    }
                }

                // А2.1. Ищем первый положительный элемент в выбранной части.
                int start = it == -1 ? 0 : it + 1;
                int ip = -1;
                for (int i = start; i < size && ip == -1; ++i) {
                    if (a[i] > 0) {
                        ip = i;
                    }
                }

                // А2.2. При равенстве минимумов сохраняем более поздний индекс.
                int imin = ip;
                if (ip != -1) {
                    for (int i = ip + 1; i < size; ++i) {
                        if (a[i] > 0 && a[i] <= a[imin]) {
                            imin = i;
                        }
                    }
                }

                std::ofstream output(argv[2]);
                if (!output) {
                    std::cerr << "Невозможно открыть файл '" << argv[2] << "' для записи\n";
                } else {
                    output << "Массив A из " << size << " элементов\n";
                    for (int i = 0; i < size; ++i) {
                        output << a[i] << (i + 1 == size ? '\n' : ' ');
                    }
                    output << "Значение для сравнения = " << t << '\n';
                    if (it != -1) {
                        output << "Номер первого элемента, большего " << t << " = " << it + 1 << '\n';
                    } else {
                        output << "Нет элементов, больших " << t << ", поиск с начала массива\n";
                    }
                    if (ip != -1) {
                        output << "Номер первого положительного элемента начиная с позиции "
                               << start + 1 << " = " << ip + 1 << '\n';
                        output << "Номер последнего минимального положительного элемента = "
                               << imin + 1 << '\n';
                    } else {
                        output << "В области поиска нет положительных элементов\n";
                    }
                    output.close();
                    if (output) {
                        status = 0;
                    } else {
                        std::cerr << "Ошибка записи файла\n";
                    }
                }
            }
        }
    }
    return status;
}
