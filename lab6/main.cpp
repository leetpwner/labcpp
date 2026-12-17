#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>

int main(int argc, char* argv[]) {
    int exitCode = 0;
    std::FILE* input = nullptr;

    if (argc != 3) {
        std::fprintf(stderr, "Использование: %s <входной файл> <выходной файл>\n", argv[0]);
        exitCode = 1;
    } else {
        input = std::fopen(argv[1], "r");
        if (input == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для чтения\n", argv[1]);
            exitCode = 1;
        }
    }

    const int maxRows = 100;
    const int maxColumns = 100;
    int a[maxRows][maxColumns];
    int m = 0;
    int n = 0;

    if (exitCode == 0) {
        // Первые два поля задают размеры, остальные содержат элементы по строкам.
        int fieldCount = 2;
        for (int field = 0; field < fieldCount && exitCode == 0; ++field) {
            char token[33] = {};
            char separator;
            const int fields = std::fscanf(input, " %32[0123456789+-]%c", token, &separator);
            char* end;
            errno = 0;
            const long value = std::strtol(token, &end, 10);

            if (errno == ERANGE || end == token || *end != '\0' || value < INT_MIN ||
                value > INT_MAX || fields < 1 || std::ferror(input) != 0 ||
                (fields == 2 && !std::isspace(static_cast<unsigned char>(separator)))) {
                std::fprintf(stderr, "Некорректные входные данные в файле '%s'\n", argv[1]);
                exitCode = 1;
            } else if (field == 0) {
                m = static_cast<int>(value);
            } else if (field == 1) {
                n = static_cast<int>(value);
                if (m < 1 || m > maxRows || n < 1 || n > maxColumns) {
                    std::fprintf(stderr,
                                 "Некорректные входные данные в файле '%s': "
                                 "число строк от 1 до %d, число столбцов от 1 до %d\n",
                                 argv[1], maxRows, maxColumns);
                    exitCode = 1;
                } else {
                    fieldCount += m * n;
                }
            } else {
                const int index = field - 2;
                a[index / n][index % n] = static_cast<int>(value);
            }
        }
        std::fclose(input);
    }

    if (exitCode == 0) {
        int firstUnordered = m;
        for (int i = 0; i < m && firstUnordered == m; ++i) {
            for (int j = 1; j < n && firstUnordered == m; ++j) {
                if (a[i][j - 1] >= a[i][j]) {
                    firstUnordered = i;
                }
            }
        }

        long long sum = 0;
        const int start = firstUnordered == m ? 0 : firstUnordered;
        for (int i = start; i < m; ++i) {
            if (a[i][0] > 0) {
                for (int j = 0; j < n; ++j) {
                    sum += a[i][j];
                }
            }
        }

        std::FILE* output = std::fopen(argv[2], "w");
        if (output == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
            exitCode = 1;
        } else {
            std::fprintf(output, "Все строки упорядочены по возрастанию: ");
            if (firstUnordered == m) {
                std::fprintf(output, "да\n");
            } else {
                std::fprintf(output, "нет\n");
                std::fprintf(output, "Номер первой неупорядоченной строки = %d\n",
                             firstUnordered + 1);
            }
            std::fprintf(output, "Общая сумма = %lld\n", sum);

            const bool writeFailed = std::ferror(output) != 0;
            if (std::fclose(output) != 0 || writeFailed) {
                std::fprintf(stderr, "Ошибка записи в файл '%s'\n", argv[2]);
                exitCode = 1;
            }
        }
    }

    return exitCode;
}
