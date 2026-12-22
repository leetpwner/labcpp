#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 33 + 1;
    int size = 0;
    double a[N];
    double c[N];
    int status = 1;
    std::FILE* file = nullptr;

    if (argc < 3) {
        std::fprintf(stderr, "Недостаточно параметров!\n");
    } else if ((file = std::fopen(argv[1], "r")) == nullptr) {
        std::fprintf(stderr, "Невозможно открыть файл '%s' для чтения\n", argv[1]);
    } else {
        bool valid = std::fscanf(file, "%d", &size) == 1 && size == N;
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &a[i]) == 1 && std::isfinite(a[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &c[i]) == 1 && std::isfinite(c[i]);
        }
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size - 1 && first == -1; ++i) {
                if (a[i] == 0 || a[i + 1] == 0 || std::abs(a[i + 1] / a[i] - a[1] / a[0]) > 1e-9) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int next = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] > 0) {
                        c[next++] = a[i];
                    }
                }
                for (int i = 0; i < size; ++i) {
                    if (a[i] <= 0) {
                        c[next++] = a[i];
                    }
                }
                std::fprintf(file, "C =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(c[i]));
                }
                std::fprintf(file, "\n");
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double one = c[0];
                double two = one;
                for (int i = 1; i < size; ++i) {
                    double value = c[i];
                    if (value < one) {
                        two = one;
                        one = value;
                    } else if (i == 1 || value < two) {
                        two = value;
                    }
                }
                std::fprintf(file, "Сумма = %.2f\n", one + two);
            }

            bool written = !std::ferror(file);
            if (std::fclose(file) == 0 && written) {
                status = 0;
            } else {
                std::fprintf(stderr, "Ошибка записи файла\n");
            }
        }
    }
    return status;
}
