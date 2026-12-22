#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 11 + 1;
    int size = 0;
    int a[N];
    double c[N];
    int divisor;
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
                if (a[i] % static_cast<long long>(divisor) == 0) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                double best = 0;
                int pos = -1;
                for (int i = 0; i < size; ++i) {
                    if (a[i] != 0) {
                        double value = 2.0 / a[i] + 1.0 * a[i] * a[i];
                        if (pos == -1 || value < best) {
                            best = value;
                            pos = i;
                        }
                    }
                }
                if (pos >= 0) {
                    std::fprintf(file, "Экстремум = %.2f\n", best);
                } else {
                    std::fprintf(file, "Экстремум = не определено\n");
                }
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double sa = 0, sc = 0;
                int ka = 0, kc = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] > 0) {
                        sa += a[i];
                        ++ka;
                    }
                    if (c[i] > 0) {
                        sc += c[i];
                        ++kc;
                    }
                }
                if (ka > 0 && kc > 0) {
                    std::fprintf(file, "Корень = %.2f\n", std::sqrt((sa / ka) * (sc / kc)));
                } else {
                    std::fprintf(file, "Корень = не определено\n");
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
