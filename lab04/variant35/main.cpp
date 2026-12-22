#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 35 + 1;
    int size = 0;
    int a[N];
    int k;
    int m;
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
        valid = valid && std::fscanf(file, "%d", &k) == 1;
        valid = valid && std::fscanf(file, "%d", &m) == 1;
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
                int length = 0, longest = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] % static_cast<long long>(k) == 0) {
                        ++length;
                    } else {
                        length = 0;
                    }
                    if (length > longest) {
                        longest = length;
                    }
                }
                std::fprintf(file, "Максимальная длина = %d\n", longest);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double sum = 0;
                int count = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] > 0) {
                        ++count;
                        sum += std::log(a[i]);
                    }
                }
                std::fprintf(file, "Количество = %d\n", count);
                if (count > 0) {
                    std::fprintf(file, "Среднее геометрическое = %.2f\n", std::exp(sum / count));
                } else {
                    std::fprintf(file, "Среднее геометрическое = не определено\n");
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
