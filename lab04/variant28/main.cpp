#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 28 + 1;
    int size = 0;
    int a[N];
    double c[N];
    int divisor;
    double e;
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
        valid = valid && std::fscanf(file, "%lf", &e) == 1 && std::isfinite(e);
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
                int count = 0;
                for (int i = 0; i < size; ++i) {
                    if (std::abs(c[i] - a[i]) <= e) {
                        c[i] = a[i];
                        ++count;
                    }
                }
                std::fprintf(file, "C =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(c[i]));
                }
                std::fprintf(file, "\n");
                std::fprintf(file, "Замен = %d\n", count);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                int length = 0, longest = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] < c[i]) {
                        ++length;
                    } else {
                        length = 0;
                    }
                    if (length > longest) {
                        longest = length;
                    }
                }
                std::fprintf(file, "Максимальная длина = %d\n", longest);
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
