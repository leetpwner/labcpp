#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int MAX_SIZE = 10;
    double a[MAX_SIZE], c[MAX_SIZE], b, d;
    int size;
    int status = 1;
    std::FILE* file = nullptr;

    if (argc < 3) {
        std::printf("Недостаточно параметров!\n");
    } else if ((file = std::fopen(argv[1], "r")) == nullptr) {
        std::printf("Невозможно открыть файл '%s' для чтения\n", argv[1]);
    } else {
        // Ввод исходных данных
        bool valid = std::fscanf(file, "%d", &size) == 1 && size >= 1 && size <= MAX_SIZE;
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &a[i]) == 1 && std::isfinite(a[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &c[i]) == 1 && std::isfinite(c[i]);
        }
        valid = valid && std::fscanf(file, "%lf%lf", &b, &d) == 2 &&
                std::isfinite(b) && std::isfinite(d) && b <= d;
        std::fclose(file);

        if (!valid) {
            std::printf("Некорректные входные данные\n");
        } else {
            // Поиск первого положительного элемента
            int np = -1;
            for (int i = 0; i < size && np == -1; ++i) {
                if (a[i] > 0) {
                    np = i;
                }
            }

            bool exists = np != -1;
            double s = 0;
            int k = 0;
            int imin = 0;
            if (exists) {
                for (int i = 0; i < size; ++i) {
                    if (b <= a[i] && a[i] <= d) {
                        s += a[i];
                        ++k;
                    }
                }
            } else {
                for (int i = 1; i < size; ++i) {
                    if (std::abs(c[i]) < std::abs(c[imin])) {
                        imin = i;
                    }
                }
            }

            // Вывод результатов
            file = std::fopen(argv[2], "w");
            if (!file) {
                std::printf("Невозможно открыть файл '%s' для записи\n", argv[2]);
            } else {
                std::fprintf(file, "Массив A из %d элементов\n", size);
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, "%8.2f ", a[i]);
                }
                std::fprintf(file, "\nМассив C из %d элементов\n", size);
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, "%8.2f ", c[i]);
                }
                std::fprintf(file, "\n");
                if (exists) {
                    std::fprintf(file, "В массиве A есть положительный элемент, его номер = %d\n", np + 1);
                    if (k == 0) {
                        std::fprintf(file, "В массиве A нет элементов, попадающих на отрезок [%.2f, %.2f]\n", b, d);
                    } else {
                        std::fprintf(file, "Сумма элементов массива A, попадающих на отрезок [%.2f, %.2f] = %.2f\n", b, d, s);
                        std::fprintf(file, "Количество элементов массива A, попадающих на отрезок [%.2f, %.2f] = %d\n", b, d, k);
                    }
                } else {
                    std::fprintf(file, "В массиве A нет положительных элементов\n");
                    std::fprintf(file, "Номер наименьшего по абсолютной величине элемента массива C = %d\n", imin + 1);
                }
                bool written = !std::ferror(file);
                if (std::fclose(file) == 0 && written) {
                    status = 0;
                } else {
                    std::printf("Ошибка записи файла '%s'\n", argv[2]);
                }
            }
        }
    }
    return status;
}
