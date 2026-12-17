#include "matrix.h"
#include <iostream>

int main(int argc, char* argv[]) {
    int status = 1;
    std::ifstream input;
    if (argc == 3) {
        input.open(argv[1]);
    }
    if (argc != 3) {
        std::cerr << "Запуск: lab12 input.txt output.txt\n";
    } else if (!input) {
        std::cerr << "Ошибка открытия файла.\n";
    } else {
        const char names[] = "ABC";
        long long matrix[COUNT][LIMIT][LIMIT], minimum[COUNT];
        int rows[COUNT], cols[COUNT];
        bool valid = true;
        for (int k = 0; k < COUNT && valid; ++k) {
            valid = readMatrix(input, matrix[k], rows[k], cols[k]);
            for (int p = 0; p < k && valid; ++p) {
                valid = rows[k] != rows[p] || cols[k] != cols[p];
            }
        }
        input.close();
        std::ofstream output(argv[2]);
        if (!output) {
            std::cerr << "Ошибка открытия файла.\n";
        } else if (!valid) {
            output << "Ошибка ввода или совпадение размеров.\n";
        } else {
            bool defined = true;
            for (int k = 0; k < COUNT; ++k) {
                minimum[k] = positiveMinimum(matrix[k], rows[k], cols[k]);
                if (minimum[k] == 0) {
                    output << names[k] << ": нет положительных элементов.\n";
                    defined = false;
                }
            }
            if (defined) {
                const long long result = minimum[0] * minimum[1] - minimum[2];
                output << "Amin * Bmin - Cmin = " << result << '\n';
                for (int k = 0; k < COUNT; ++k) {
                    subtractMinimum(matrix[k], rows[k], cols[k], minimum[k]);
                    writeMatrix(output, matrix[k], rows[k], cols[k], names[k], minimum[k]);
                }
            }
            status = 0;
        }
    }
    return status;
}
