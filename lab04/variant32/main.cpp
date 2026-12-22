#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 32 + 1;
    int size = 0;
    double a[N];
    double c[N];
    double target;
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
        valid = valid && std::fscanf(file, "%lf", &target) == 1 && std::isfinite(target);
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (a[i] * a[i] > target) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int count = 0;
                for (int i = 0; i < size; ++i) {
                    int j = size - 1 - i;
                    if (a[i] != c[j]) {
                        double temp = a[i];
                        a[i] = c[j];
                        c[j] = temp;
                    } else {
                        ++count;
                    }
                }
                std::fprintf(file, "A =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(a[i]));
                }
                std::fprintf(file, "\n");
                std::fprintf(file, "C =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(c[i]));
                }
                std::fprintf(file, "\n");
                std::fprintf(file, "Равных пар = %d\n", count);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double best = 0;
                int pos = -1;
                for (int i = 0; i < size; ++i) {
                    if (c[size - 1 - i] != 0) {
                        double value = a[i] / c[size - 1 - i];
                        if (pos == -1 || value > best) {
                            best = value;
                            pos = i;
                        }
                    }
                }
                if (pos >= 0) {
                    std::fprintf(file, "Номер = %d\n", pos + 1);
                } else {
                    std::fprintf(file, "Номер = не определено\n");
                }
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
