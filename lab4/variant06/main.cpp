#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 6 + 1;
    int size = 0;
    int a[N];
    double c[N];
    double w;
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
        valid = valid && std::fscanf(file, "%lf", &w) == 1 && std::isfinite(w);
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (a[i] % 2 == 0) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                double high = a[0], low = c[0];
                for (int i = 1; i < size; ++i) {
                    if (a[i] > high) {
                        high = a[i];
                    }
                    if (c[i] < low) {
                        low = c[i];
                    }
                }
                std::fprintf(file, "Произведение = %.2f\n", high * low);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double s1 = 0, s2 = 0;
                int k1 = 0, k2 = 0;
                for (int i = 0; i < size; ++i) {
                    if (c[i] > w) {
                        s1 += c[i];
                        ++k1;
                    }
                    if (c[i] < -w) {
                        s2 += c[i];
                        ++k2;
                    }
                }
                std::fprintf(file, "S1 = %.2f\n", s1);
                std::fprintf(file, "K1 = %d\n", k1);
                std::fprintf(file, "S2 = %.2f\n", s2);
                std::fprintf(file, "K2 = %d\n", k2);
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
