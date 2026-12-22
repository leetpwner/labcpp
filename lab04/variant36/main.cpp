#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 36 + 1;
    int size = 0;
    int a[N];
    double c[N];
    int k;
    int m;
    double d;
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
        valid = valid && std::fscanf(file, "%d", &k) == 1;
        valid = valid && std::fscanf(file, "%d", &m) == 1;
        valid = valid && std::fscanf(file, "%lf", &d) == 1 && std::isfinite(d);
        valid = valid && k != 0 && m != 0;
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (a[i] % static_cast<long long>(k) == 0 && a[i] % static_cast<long long>(m) != 0) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int count = 0;
                double sum = 0;
                for (int i = 0; i < size; ++i) {
                    sum += c[i];
                    if (a[i] >= 0 && c[i] >= 0 && std::sqrt(a[i] * c[i]) <= d) {
                        ++count;
                    }
                }
                std::fprintf(file, "Количество = %d\n", count);
                std::fprintf(file, "Среднее C = %.2f\n", sum / size);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                int posA = 0, posC = 0;
                for (int i = 1; i < size; ++i) {
                    if (a[i] > a[posA]) {
                        posA = i;
                    }
                    if (c[i] < c[posC]) {
                        posC = i;
                    }
                }
                std::fprintf(file, "Номер максимума A = %d\n", posA + 1);
                std::fprintf(file, "Номер минимума C = %d\n", posC + 1);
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
