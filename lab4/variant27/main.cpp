#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 27 + 1;
    int size = 0;
    int a[N];
    double c[N];
    int divisor;
    double k;
    double m;
    int status = 1;
    std::FILE* file = nullptr;

    if (argc < 3) {
        std::fprintf(stderr, "Недостаточно параметров!\n");
    } else if ((file = std::fopen(argv[1], "r")) == nullptr) {
        std::fprintf(stderr, "Невозможно открыть файл '%s' для чтения\n", argv[1]);
    } else {
        bool valid = std::fscanf(file, "%d", &size) == 1 && size == N;
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%d", &a[i]) == 1;
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &c[i]) == 1 && std::isfinite(c[i]);
        }
        valid = valid && std::fscanf(file, "%d", &divisor) == 1;
        valid = valid && std::fscanf(file, "%lf", &k) == 1 && std::isfinite(k);
        valid = valid && std::fscanf(file, "%lf", &m) == 1 && std::isfinite(m);
        valid = valid && divisor != 0;
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (a[i] % static_cast<long long>(divisor) != 0) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                double result[N];
                int count = 0;
                for (int i = 0; i < size; ++i) {
                    result[i] = a[i] > 0 ? a[i] * k : a[i] / 2.0;
                    if (std::abs(result[i]) <= m) {
                        ++count;
                    }
                }
                std::fprintf(file, "A =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(result[i]));
                }
                std::fprintf(file, "\n");
                std::fprintf(file, "Количество = %d\n", count);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double one = c[0];
                double two = one;
                for (int i = 1; i < size; ++i) {
                    double value = c[i];
                    if (value > one) {
                        two = one;
                        one = value;
                    } else if (i == 1 || value > two) {
                        two = value;
                    }
                }
                std::fprintf(file, "Первый = %.2f\n", one);
                std::fprintf(file, "Второй = %.2f\n", two);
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
