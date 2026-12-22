#include <fstream>
#include <iostream>

bool readMatrix(std::ifstream& input, int matrix[][100], int& rows, int& cols, double& v) {
    bool valid = (input >> rows >> cols >> v) && rows > 0 && rows <= 100
                 && cols > 0 && cols <= 100 && v > 0;
    for (int i = 0; valid && i < rows; ++i) {
        for (int j = 0; valid && j < cols; ++j) {
            valid = bool(input >> matrix[i][j]);
        }
    }
    return valid;
}

int makeArray(const int matrix[][100], int rowBegin, int rowEnd,
              int colBegin, int colEnd, double v, int result[]) {
    int length = 0;
    for (int i = rowBegin; i < rowEnd; ++i) {
        for (int j = colBegin; j < colEnd; ++j) {
            if (matrix[i][j] < -v || matrix[i][j] > v) {
                result[length++] = matrix[i][j];
            }
        }
    }
    return length;
}

int minimum(const int values[], int length) {
    int smallest = values[0];
    for (int i = 1; i < length; ++i) {
        if (values[i] < smallest) {
            smallest = values[i];
        }
    }
    return smallest;
}

void removeMultiples(int values[], int& length, long long divisor) {
    int kept = 0;
    for (int i = 0; i < length; ++i) {
        if (values[i] % divisor != 0) {
            values[kept++] = values[i];
        }
    }
    length = kept;
}

void writeArray(std::ofstream& output, char name, const int values[], int length) {
    output << name << " (" << length << "):";
    if (length == 0) {
        output << " пусто";
    }
    for (int i = 0; i < length; ++i) {
        output << ' ' << values[i];
    }
    output << '\n';
}

int main(int argc, char* argv[]) {
    int status = 1;
    std::ifstream input;
    if (argc == 3) {
        input.open(argv[1]);
    }
    if (argc != 3) {
        std::cerr << "Запуск: lab09 input.txt output.txt\n";
    } else if (!input) {
        std::cerr << "Ошибка открытия файла.\n";
    } else {
        int matrix[100][100], arrays[3][10000];
        int rows[3], cols[3], length[3];
        double v;
        bool valid = true;
        for (int k = 0; k < 3 && valid; ++k) {
            valid = readMatrix(input, matrix, rows[k], cols[k], v);
            for (int p = 0; p < k && valid; ++p) {
                valid = rows[k] != rows[p] || cols[k] != cols[p];
            }
            if (valid) {
                int rowBegin = k == 1 ? rows[k] - rows[k] / 2 : 0;
                int rowEnd = k == 0 ? rows[k] / 2 : rows[k];
                int colEnd = k == 2 ? cols[k] / 2 : cols[k];
                length[k] = makeArray(matrix, rowBegin, rowEnd, 0, colEnd, v, arrays[k]);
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
                if (rows[k] % 2 != 0) {
                    output << "abc"[k] << ": нечётное число строк.\n";
                }
                if (cols[k] % 2 != 0) {
                    output << "abc"[k] << ": нечётное число столбцов.\n";
                }
                writeArray(output, "abc"[k], arrays[k], length[k]);
            }
            if (length[0] && length[1] && length[2]) {
                for (int k = 1; k < 3; ++k) {
                    removeMultiples(arrays[0], length[0], minimum(arrays[k], length[k]));
                    output << (k == 1 ? "После первого удаления " : "После второго удаления ");
                    writeArray(output, 'a', arrays[0], length[0]);
                }
            } else {
                output << "Есть пустой массив. Удаление не выполняется.\n";
            }
            status = 0;
        }
    }
    return status;
}
