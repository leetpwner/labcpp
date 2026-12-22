#include "matrix.h"
#include <iostream>

int main(int argc, char* argv[]) {
    int status = 1;
    std::ifstream input;
    if (argc == 3) {
        input.open(argv[1]);
    }
    if (argc != 3) {
        std::cerr << "Запуск: lab12-v15 input.txt output.txt\n";
    } else if (!input) {
        std::cerr << "Ошибка открытия файла.\n";
    } else {
        int matrix[3][LIMIT][LIMIT], threshold[3], maximum[3];
        int rows[3], cols[3];
        bool valid = true;
        for (int k = 0; k < 3 && valid; ++k) {
            valid = readMatrix(input, matrix[k], rows[k], cols[k], threshold[k]);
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
            for (int k = 0; k < 3; ++k) {
                maximum[k] = matrixMaximum(matrix[k], rows[k], cols[k]);
            }
            if (maximum[0] == maximum[1] && maximum[1] == maximum[2]) {
                int counts[LIMIT];
                for (int k = 0; k < 3; ++k) {
                    for (int i = 0; i < rows[k]; ++i) {
                        counts[i] = countAbove(matrix[k][i], cols[k], threshold[k]);
                    }
                    writeArray(output, "ABC"[k], counts, rows[k]);
                }
            } else {
                output << "Максимумы матриц различаются.\n";
            }
            status = 0;
        }
    }
    return status;
}
