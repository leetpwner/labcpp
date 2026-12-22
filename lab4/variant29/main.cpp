#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 29 + 1;
    int size = 0;
    double x[N];
    double y[N];
    int status = 1;
    std::FILE* file = nullptr;

    if (argc < 3) {
        std::fprintf(stderr, "Недостаточно параметров!\n");
    } else if ((file = std::fopen(argv[1], "r")) == nullptr) {
        std::fprintf(stderr, "Невозможно открыть файл '%s' для чтения\n", argv[1]);
    } else {
        bool valid = std::fscanf(file, "%d", &size) == 1 && size == N;
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &x[i]) == 1 && std::isfinite(x[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &y[i]) == 1 && std::isfinite(y[i]);
        }
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 1; i < size - 1 && first == -1; ++i) {
                if (std::abs((x[i + 1] - x[i]) - (x[1] - x[0])) > 1e-9) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int count = 0;
                for (int i = 0; i < size; ++i) {
                    if (x[i] == y[i]) {
                        ++count;
                    }
                    y[i] = std::abs(x[i] - y[i]);
                }
                std::fprintf(file, "Y =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(y[i]));
                }
                std::fprintf(file, "\n");
                std::fprintf(file, "Равных пар = %d\n", count);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double one = y[1] * y[0];
                double two = one;
                for (int i = 2; i < size; ++i) {
                    double value = y[i] * y[i - 1];
                    if (value > one) {
                        two = one;
                        one = value;
                    } else if (i == 2 || value > two) {
                        two = value;
                    }
                }
                std::fprintf(file, "Первое = %.2f\n", one);
                std::fprintf(file, "Второе = %.2f\n", two);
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
